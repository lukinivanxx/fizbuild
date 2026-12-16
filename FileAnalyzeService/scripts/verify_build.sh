#!/usr/bin/env bash
set -uo pipefail

# Usage: verify_build.sh <artifact_path> <expected_build_system> [timeout_seconds]
# Exit codes:
#   0 = Build succeeded (student submission passed)
#   2 = Student submission invalid or build failed (record as failed BuildReport)
#   1 = Internal script/system error

if [ "$#" -lt 2 ]; then
    echo "Internal error: missing arguments (expected <artifact_path> <CMake|Meson> [timeout])" >&2
    exit 1
fi

ARTIFACT_PATH="$1"
BUILD_SYSTEM="$2"
BUILD_TIMEOUT="${3:-30}"

if [ ! -f "$ARTIFACT_PATH" ]; then
    echo "Internal error: artifact not found at $ARTIFACT_PATH" >&2
    exit 1
fi

SANDBOX_DIR="$(mktemp -d /tmp/fizbuild_sandbox.XXXXXX)"
cleanup() {
    rm -rf "$SANDBOX_DIR"
}
trap cleanup EXIT

SRC_STAGE="$SANDBOX_DIR/src"
mkdir -p "$SRC_STAGE"

FILENAME="$(basename "$ARTIFACT_PATH")"
LOWER_NAME="$(echo "$FILENAME" | tr '[:upper:]' '[:lower:]')"

# 1. Extract archive or stage single source file
case "$LOWER_NAME" in
    *.zip)
        if ! command -v unzip >/dev/null 2>&1; then
            echo "Internal error: 'unzip' utility is not installed on host" >&2
            exit 1
        fi
        if ! unzip -q "$ARTIFACT_PATH" -d "$SRC_STAGE" 2>"$SANDBOX_DIR/extract.err"; then
            echo "Archive extraction failed: $(head -n 5 "$SANDBOX_DIR/extract.err")"
            exit 2
        fi
        ;;
    *.tar.gz|*.tgz)
        if ! tar -xzf "$ARTIFACT_PATH" -C "$SRC_STAGE" 2>"$SANDBOX_DIR/extract.err"; then
            echo "Archive extraction failed: $(head -n 5 "$SANDBOX_DIR/extract.err")"
            exit 2
        fi
        ;;
    *.tar)
        if ! tar -xf "$ARTIFACT_PATH" -C "$SRC_STAGE" 2>"$SANDBOX_DIR/extract.err"; then
            echo "Archive extraction failed: $(head -n 5 "$SANDBOX_DIR/extract.err")"
            exit 2
        fi
        ;;
    *.cpp|*.cc|*.cxx)
        cp "$ARTIFACT_PATH" "$SRC_STAGE/"
        ;;
    *)
        echo "Unsupported artifact format '$FILENAME'. Expected .zip, .tar.gz, .tar, or .cpp"
        exit 2
        ;;
esac

# Strip macOS metadata folders if present so they don't confuse root detection
rm -rf "$SRC_STAGE/__MACOSX"

# 2. Locate project root containing the expected build file
PROJECT_ROOT=""
case "$BUILD_SYSTEM" in
    CMake)
        BUILD_FILE="$(find "$SRC_STAGE" -maxdepth 3 -name "CMakeLists.txt" -print -quit)"
        if [ -z "$BUILD_FILE" ]; then
            echo "Missing CMakeLists.txt in submitted archive (expected build system: CMake)."
            exit 2
        fi
        PROJECT_ROOT="$(dirname "$BUILD_FILE")"
        ;;
    Meson)
        BUILD_FILE="$(find "$SRC_STAGE" -maxdepth 3 -name "meson.build" -print -quit)"
        if [ -z "$BUILD_FILE" ]; then
            echo "Missing meson.build in submitted archive (expected build system: Meson)."
            exit 2
        fi
        PROJECT_ROOT="$(dirname "$BUILD_FILE")"
        ;;
    *)
        echo "Internal error: unsupported build system '$BUILD_SYSTEM'" >&2
        exit 1
        ;;
esac

# Verify at least one C++ source file exists
CPP_COUNT="$(find "$PROJECT_ROOT" -maxdepth 4 \( -name "*.cpp" -o -name "*.cc" -o -name "*.cxx" \) | wc -l)"
if [ "$CPP_COUNT" -eq 0 ]; then
    echo "No C++ source files (.cpp/.cc/.cxx) found in project directory."
    exit 2
fi

BUILD_DIR="$SANDBOX_DIR/build"
LOG_FILE="$SANDBOX_DIR/build.log"

# 3. Configure and compile inside sandbox with timeout
if [ "$BUILD_SYSTEM" = "CMake" ]; then
    if ! timeout "$BUILD_TIMEOUT" cmake -S "$PROJECT_ROOT" -B "$BUILD_DIR" >"$LOG_FILE" 2>&1; then
        RC=$?
        if [ "$RC" -eq 124 ]; then
            echo "CMake configuration timed out after ${BUILD_TIMEOUT}s."
            exit 2
        fi
        echo "CMake configuration failed:"
        tail -n 20 "$LOG_FILE"
        exit 2
    fi

    if ! timeout "$BUILD_TIMEOUT" cmake --build "$BUILD_DIR" -j2 >>"$LOG_FILE" 2>&1; then
        RC=$?
        if [ "$RC" -eq 124 ]; then
            echo "CMake build timed out after ${BUILD_TIMEOUT}s."
            exit 2
        fi
        echo "CMake compilation failed:"
        tail -n 25 "$LOG_FILE"
        exit 2
    fi

    echo "CMake configure and build succeeded ($CPP_COUNT C++ source file(s) compiled)."
    exit 0

elif [ "$BUILD_SYSTEM" = "Meson" ]; then
    if ! command -v meson >/dev/null 2>&1; then
        echo "Internal error: 'meson' is not installed on host" >&2
        exit 1
    fi
    if ! timeout "$BUILD_TIMEOUT" meson setup "$BUILD_DIR" "$PROJECT_ROOT" >"$LOG_FILE" 2>&1; then
        RC=$?
        if [ "$RC" -eq 124 ]; then
            echo "Meson setup timed out after ${BUILD_TIMEOUT}s."
            exit 2
        fi
        echo "Meson setup failed:"
        tail -n 20 "$LOG_FILE"
        exit 2
    fi

    if ! timeout "$BUILD_TIMEOUT" meson compile -C "$BUILD_DIR" >>"$LOG_FILE" 2>&1; then
        RC=$?
        if [ "$RC" -eq 124 ]; then
            echo "Meson compilation timed out after ${BUILD_TIMEOUT}s."
            exit 2
        fi
        echo "Meson compilation failed:"
        tail -n 25 "$LOG_FILE"
        exit 2
    fi

    echo "Meson setup and compilation succeeded ($CPP_COUNT C++ source file(s) compiled)."
    exit 0
fi
