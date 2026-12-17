#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
FIXTURES_DIR="$ROOT_DIR/test/fixtures"
STORE_URL="${STORE_URL:-http://localhost:8081}"
ANALYZE_URL="${ANALYZE_URL:-http://localhost:8082}"
TEACHER_PASS="${TEACHER_PASSPHRASE:-secret-teacher-pass}"

TMP_ARCHIVES_DIR="$(mktemp -d /tmp/fizbuild_e2e_zips.XXXXXX)"
STARTED_ANALYZE_PID=""
STARTED_STORE_PID=""

cleanup() {
    rm -rf "$TMP_ARCHIVES_DIR"
    if [ -n "$STARTED_STORE_PID" ]; then
        kill "$STARTED_STORE_PID" 2>/dev/null || true
    fi
    if [ -n "$STARTED_ANALYZE_PID" ]; then
        kill "$STARTED_ANALYZE_PID" 2>/dev/null || true
    fi
}
trap cleanup EXIT

parse_json() {
    python3 -c "import sys, json; data = json.load(sys.stdin); print($1)"
}

assert_status() {
    local actual="$1"
    local expected="$2"
    local label="$3"
    if [ "$actual" != "$expected" ]; then
        echo "[FAIL] $label: expected HTTP $expected, got $actual" >&2
        exit 1
    fi
    echo "[PASS] $label (HTTP $actual)"
}

echo "=== 0. Building Services & Packaging Test Archives ==="
chmod +x "$ROOT_DIR/FileAnalyzeService/scripts/verify_build.sh"

cmake -S "$ROOT_DIR/FileAnalyzeService" -B "$ROOT_DIR/FileAnalyzeService/build" >/dev/null
cmake --build "$ROOT_DIR/FileAnalyzeService/build" -j >/dev/null

cmake -S "$ROOT_DIR/FileStoreService" -B "$ROOT_DIR/FileStoreService/build" >/dev/null
cmake --build "$ROOT_DIR/FileStoreService/build" -j >/dev/null

for case_name in cmake_pass cmake_fail meson_pass meson_fail; do
    (
        cd "$FIXTURES_DIR/$case_name"
        zip -q -r "$TMP_ARCHIVES_DIR/${case_name}.zip" .
    )
done
echo "[PASS] Built C++ services and packaged 4 archives in $TMP_ARCHIVES_DIR"

# Start services automatically if not already listening
if ! curl -sf "$ANALYZE_URL/api/health" >/dev/null 2>&1; then
    (
        cd "$ROOT_DIR/FileAnalyzeService"
        ./build/FileAnalyzeService >/tmp/fizbuild_e2e_analyze.log 2>&1 &
        echo $! > "$TMP_ARCHIVES_DIR/analyze.pid"
    )
    STARTED_ANALYZE_PID="$(cat "$TMP_ARCHIVES_DIR/analyze.pid")"
    sleep 1
fi

if ! curl -sf "$STORE_URL/api/health" >/dev/null 2>&1; then
    (
        cd "$ROOT_DIR/FileStoreService"
        ./build/FileStoreService >/tmp/fizbuild_e2e_store.log 2>&1 &
        echo $! > "$TMP_ARCHIVES_DIR/store.pid"
    )
    STARTED_STORE_PID="$(cat "$TMP_ARCHIVES_DIR/store.pid")"
    sleep 1
fi

echo ""
echo "=== 1. Checking Service Health ==="
STATUS=$(curl -s -o /dev/null -w "%{http_code}" "$STORE_URL/api/health")
assert_status "$STATUS" "200" "FileStoreService /api/health"

STATUS=$(curl -s -o /dev/null -w "%{http_code}" "$ANALYZE_URL/api/health")
assert_status "$STATUS" "200" "FileAnalyzeService /api/health"

echo ""
echo "=== 2. Testing Teacher Auth Rejection ==="
STATUS=$(curl -s -o /dev/null -w "%{http_code}" -X POST "$STORE_URL/api/assignments" \
    -H "Content-Type: application/json" \
    -H "X-Teacher-Passphrase: wrong-passphrase" \
    -d '{"name":"Unauthorized Lab","dueDate":"2026-12-31T23:59:59Z","buildSystem":"CMake"}')
assert_status "$STATUS" "401" "Reject invalid teacher passphrase"

echo ""
echo "=== 3. Creating CMake and Meson Assignments ==="
CMAKE_RESP=$(curl -s -w "\n%{http_code}" -X POST "$STORE_URL/api/assignments" \
    -H "Content-Type: application/json" \
    -H "X-Teacher-Passphrase: $TEACHER_PASS" \
    -d '{"name":"E2E Lab 1: CMake","dueDate":"2026-12-31T23:59:59Z","buildSystem":"CMake"}')
CMAKE_STATUS=$(echo "$CMAKE_RESP" | tail -n1)
CMAKE_BODY=$(echo "$CMAKE_RESP" | sed '$d')
assert_status "$CMAKE_STATUS" "201" "Create CMake assignment"
CMAKE_ID=$(echo "$CMAKE_BODY" | parse_json "data['id']")

MESON_RESP=$(curl -s -w "\n%{http_code}" -X POST "$STORE_URL/api/assignments" \
    -H "Content-Type: application/json" \
    -H "X-Teacher-Passphrase: $TEACHER_PASS" \
    -d '{"name":"E2E Lab 2: Meson","dueDate":"2026-12-31T23:59:59Z","buildSystem":"Meson"}')
MESON_STATUS=$(echo "$MESON_RESP" | tail -n1)
MESON_BODY=$(echo "$MESON_RESP" | sed '$d')
assert_status "$MESON_STATUS" "201" "Create Meson assignment"
MESON_ID=$(echo "$MESON_BODY" | parse_json "data['id']")

echo ""
echo "=== 4. Submitting 4 Test Archives (CMake/Meson x Pass/Fail) ==="
submit_and_check() {
    local assign_id="$1"
    local student_id="$2"
    local zip_file="$3"
    local expected_analysis="$4"
    local label="$5"

    local resp
    resp=$(curl -s -w "\n%{http_code}" -X POST "$STORE_URL/api/assignments/$assign_id/submissions" \
        -F "studentId=$student_id" \
        -F "file=@$TMP_ARCHIVES_DIR/$zip_file")
    local code
    code=$(echo "$resp" | tail -n1)
    local body
    body=$(echo "$resp" | sed '$d')

    assert_status "$code" "201" "$label upload"
    local actual_analysis
    actual_analysis=$(echo "$body" | parse_json "data['analysis']['status']")
    if [ "$actual_analysis" != "$expected_analysis" ]; then
        echo "[FAIL] $label: expected analysis='$expected_analysis', got '$actual_analysis'" >&2
        echo "       Body: $body" >&2
        exit 1
    fi
    echo "[PASS] $label build verification -> status='$actual_analysis'"
    LAST_SUB_ID=$(echo "$body" | parse_json "data['id']")
}

submit_and_check "$CMAKE_ID" "e2e-stud-1" "cmake_pass.zip" "passed" "CMake valid project"
submit_and_check "$CMAKE_ID" "e2e-stud-2" "cmake_fail.zip" "failed" "CMake broken project"
FAILED_CMAKE_SUB_ID="$LAST_SUB_ID"

submit_and_check "$MESON_ID" "e2e-stud-3" "meson_pass.zip" "passed" "Meson valid project"
submit_and_check "$MESON_ID" "e2e-stud-4" "meson_fail.zip" "failed" "Meson broken project"

echo ""
echo "=== 5. Testing Report Query & Teacher Manual Override ==="
REPORT_STATUS=$(curl -s -o /dev/null -w "%{http_code}" "$ANALYZE_URL/api/submissions/$FAILED_CMAKE_SUB_ID/report")
assert_status "$REPORT_STATUS" "200" "Fetch failed CMake build report"

OVERRIDE_RESP=$(curl -s -w "\n%{http_code}" -X PATCH "$ANALYZE_URL/api/submissions/$FAILED_CMAKE_SUB_ID/report/override" \
    -H "Content-Type: application/json" \
    -H "X-Teacher-Passphrase: $TEACHER_PASS" \
    -d '{"passed":true,"comment":"E2E override verified"}')
OVERRIDE_STATUS=$(echo "$OVERRIDE_RESP" | tail -n1)
OVERRIDE_BODY=$(echo "$OVERRIDE_RESP" | sed '$d')
assert_status "$OVERRIDE_STATUS" "200" "Teacher manual override"

IS_OVERRIDDEN=$(echo "$OVERRIDE_BODY" | parse_json "data['overridden']")
NOW_PASSED=$(echo "$OVERRIDE_BODY" | parse_json "data['passed']")
if [ "$IS_OVERRIDDEN" != "True" ] || [ "$NOW_PASSED" != "True" ]; then
    echo "[FAIL] Override flags not updated properly: $OVERRIDE_BODY" >&2
    exit 1
fi
echo "[PASS] Override persisted (passed=True, overridden=True)"

echo ""
echo "=== 6. Testing Student & Teacher Submission Queries ==="
STATUS=$(curl -s -o /dev/null -w "%{http_code}" "$STORE_URL/api/students/e2e-stud-1/submissions")
assert_status "$STATUS" "200" "Query student submissions"

STATUS=$(curl -s -o /dev/null -w "%{http_code}" \
    -H "X-Teacher-Passphrase: $TEACHER_PASS" \
    "$STORE_URL/api/assignments/$CMAKE_ID/submissions")
assert_status "$STATUS" "200" "Query assignment submissions (teacher)"

echo ""
echo "=== 7. Testing FileAnalyzeService Outage & Rollback (502 Bad Gateway) ==="
ARTIFACTS_DIR="$ROOT_DIR/FileStoreService/data/artifacts"
BEFORE_COUNT=$(find "$ARTIFACTS_DIR" -maxdepth 1 -type f 2>/dev/null | wc -l)

ANALYZE_PID=$(pgrep -f "FileAnalyzeService" | head -n1 || true)
if [ -n "$ANALYZE_PID" ]; then
    kill "$ANALYZE_PID"
    sleep 1

    OUTAGE_STATUS=$(curl -s -o /dev/null -w "%{http_code}" -X POST "$STORE_URL/api/assignments/$CMAKE_ID/submissions" \
        -F "studentId=e2e-stud-outage" \
        -F "file=@$TMP_ARCHIVES_DIR/cmake_pass.zip")
    assert_status "$OUTAGE_STATUS" "502" "Submit while FileAnalyzeService is down"

    AFTER_COUNT=$(find "$ARTIFACTS_DIR" -maxdepth 1 -type f 2>/dev/null | wc -l)
    if [ "$BEFORE_COUNT" != "$AFTER_COUNT" ]; then
        echo "[FAIL] Orphaned artifact left behind ($BEFORE_COUNT -> $AFTER_COUNT)" >&2
        exit 1
    fi
    echo "[PASS] Compensating file rollback verified (artifact count unchanged: $AFTER_COUNT)"

    if [ -z "$STARTED_ANALYZE_PID" ]; then
        (
            cd "$ROOT_DIR/FileAnalyzeService"
            ./build/FileAnalyzeService >/tmp/fizbuild_fileanalyze_restart.log 2>&1 &
        )
        sleep 1
        RESTART_STATUS=$(curl -s -o /dev/null -w "%{http_code}" "$ANALYZE_URL/api/health")
        assert_status "$RESTART_STATUS" "200" "FileAnalyzeService restarted cleanly"
    fi
fi

echo ""
echo "ALL E2E TESTS PASSED!"
