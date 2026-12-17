#!/usr/bin/env bash
export PATH="$PATH:/usr/sbin:/sbin"
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RUNTIME_DIR="/tmp/fizbuild_run"
mkdir -p "$RUNTIME_DIR" "$ROOT_DIR/docs"

if ! command -v nginx >/dev/null 2>&1; then
    echo "Error: nginx is not installed. Install with: sudo apt install -y nginx" >&2
    exit 1
fi

chmod +x "$ROOT_DIR/FileAnalyzeService/scripts/verify_build.sh"

# Build both C++ microservices if binaries are missing
if [ ! -x "$ROOT_DIR/FileAnalyzeService/build/FileAnalyzeService" ]; then
    cmake -S "$ROOT_DIR/FileAnalyzeService" -B "$ROOT_DIR/FileAnalyzeService/build"
    cmake --build "$ROOT_DIR/FileAnalyzeService/build" -j
fi

if [ ! -x "$ROOT_DIR/FileStoreService/build/FileStoreService" ]; then
    cmake -S "$ROOT_DIR/FileStoreService" -B "$ROOT_DIR/FileStoreService/build"
    cmake --build "$ROOT_DIR/FileStoreService/build" -j
fi

# Render nginx.conf with resolved absolute project root path
sed "s|__ROOT_DIR__|$ROOT_DIR|g" \
    "$ROOT_DIR/nginx/nginx.conf" > "$RUNTIME_DIR/nginx.conf"

# Stop any previous instances cleanly
"$ROOT_DIR/stop_local.sh" >/dev/null 2>&1 || true

# 1. Start FileAnalyzeService (port 8082)
(
    cd "$ROOT_DIR/FileAnalyzeService"
    PORT=8082 ./build/FileAnalyzeService > "$RUNTIME_DIR/fileanalyze.log" 2>&1 &
    echo $! > "$RUNTIME_DIR/fileanalyze.pid"
)

# 2. Start FileStoreService (port 8081)
(
    cd "$ROOT_DIR/FileStoreService"
    FILESTORE_PORT=8081 FILEANALYZE_HOST=127.0.0.1 FILEANALYZE_PORT=8082 \
        ./build/FileStoreService > "$RUNTIME_DIR/filestore.log" 2>&1 &
    echo $! > "$RUNTIME_DIR/filestore.pid"
)

# 3. Start Nginx API Gateway (port 8080)
nginx -c "$RUNTIME_DIR/nginx.conf" -p "$RUNTIME_DIR"

sleep 1
echo "FizBuild stack started:"
echo "  API Gateway (Nginx):  http://localhost:8080"
echo "  Swagger UI:           http://localhost:8080/"
echo "  FileStoreService:     http://localhost:8081 (log: $RUNTIME_DIR/filestore.log)"
echo "  FileAnalyzeService:   http://localhost:8082 (log: $RUNTIME_DIR/fileanalyze.log)"
