#!/usr/bin/env bash
set -euo pipefail

OUT="project_dump.log"

{
    echo "=== DIRECTORY STRUCTURE ==="
    if command -v tree >/dev/null 2>&1; then
        tree -I '.git|.vscode|build*|cmake-build-*'
    else
        find . -not -path '*/.*' -not -path './build*' | sort
    fi

    echo -e "\n=== FILE CONTENTS ==="
    find . -type f \
        -not -path '*/.*' \
        -not -path './build*' \
        -not -path './cmake-build-*' \
        -not -name "$OUT" \
        -not -name "$(basename "$0")" | sort | while IFS= read -r file; do
        echo -e "\n==================== $file ===================="
        cat "$file"
    done
} > "$OUT"

echo "Saved to $OUT"
