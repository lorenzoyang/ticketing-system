#!/bin/bash

EXEC=seed_data

gcc -o "$EXEC" seed_data.c \
    ../src/common/user_array.c \
    ../src/common/user.c \
    ../src/common/ticket_list.c \
    ../src/common/ticket.c \
    ../src/server/data_manager.c \
    ../lib/cjson/cJSON.c \
    -I../src/common -I../lib/cjson

if [ $? -ne 0 ]; then
    echo "❌ Failed to compile $EXEC"
    exit 1
fi

./"$EXEC"
if [ $? -eq 0 ]; then
    echo "✅ Program ran successfully"
else
    echo "❌ Program failed to run"
fi

rm -f "$EXEC"