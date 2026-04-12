#!/bin/bash
set -e

echo "Compiling balatro-bot..."
g++-15 -std=c++17 -I../include -I../schemas -I../logger -I./api -lcurl main.cpp -o bot

echo "Resetting into menu state..."
curl -s -X POST http://127.0.0.1:12346 \
  -H "Content-Type: application/json" \
  -d '{"jsonrpc": "2.0", "method": "menu", "id": 1}'
echo "" # Just to add a newline after curl output

echo "Starting balatro-bot..."
./bot
