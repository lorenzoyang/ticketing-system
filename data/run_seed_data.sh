#!/bin/bash

set -u

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

EXEC=seed_data
CC="gcc"

INCLUDES=(
    "-I../src/common"
    "-I../lib/cjson"
)

SRCS=(
    "seed_data.c"
    "../src/common/user_array.c"
    "../src/common/user.c"
    "../src/common/ticket_list.c"
    "../src/common/ticket.c"
    "../src/server/data_manager.c"
    "../lib/cjson/cJSON.c"
)

cleanup() {
    if [ -f "$EXEC" ]; then
        rm -f "$EXEC"
    fi
}
trap cleanup EXIT

echo "Compiling $EXEC..."
if ! "$CC" -o "$EXEC" "${SRCS[@]}" "${INCLUDES[@]}"; then
    echo "ERROR: Failed to compile $EXEC"
    exit 1
fi

echo "Running $EXEC..."
./"$EXEC"
EXIT_CODE=$?

if [ $EXIT_CODE -eq 0 ]; then
    echo "OK: Program ran successfully"
else
    echo "ERROR: Program failed with exit code $EXIT_CODE"
    exit $EXIT_CODE
fi