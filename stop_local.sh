#!/usr/bin/env bash
export PATH="$PATH:/usr/sbin:/sbin"
set -euo pipefail

RUNTIME_DIR="/tmp/fizbuild_run"

if [ -f /tmp/fizbuild_nginx.pid ]; then
    nginx -s stop -c "$RUNTIME_DIR/nginx.conf" -p "$RUNTIME_DIR" 2>/dev/null || \
        kill "$(cat /tmp/fizbuild_nginx.pid)" 2>/dev/null || true
    rm -f /tmp/fizbuild_nginx.pid
fi

for svc in filestore fileanalyze; do
    if [ -f "$RUNTIME_DIR/${svc}.pid" ]; then
        PID="$(cat "$RUNTIME_DIR/${svc}.pid")"
        kill "$PID" 2>/dev/null || true
        rm -f "$RUNTIME_DIR/${svc}.pid"
    fi
done

pkill -f "FileStoreService/build/FileStoreService" 2>/dev/null || true
pkill -f "FileAnalyzeService/build/FileAnalyzeService" 2>/dev/null || true

echo "FizBuild services stopped."
