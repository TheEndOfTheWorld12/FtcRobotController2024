#!/bin/bash
# Pull the real functions out of the mod source by line range, no copying.
set -e
SRC=/home/user/FtcRobotController2024/browser-media-bridge.wh.cpp
START=$(grep -n '^bool StartsWith' "$SRC" | cut -d: -f1)
END=$(grep -n '^std::string HeaderValue' "$SRC" | cut -d: -f1)
# HeaderValue's body ends at the first lone closing brace after its signature.
CLOSE=$(awk -v s="$END" 'NR>=s && /^}$/ {print NR; exit}' "$SRC")
sed -n "${START},${CLOSE}p" "$SRC" > extracted.inc
echo "extracted lines ${START}-${CLOSE} ($(wc -l < extracted.inc) lines)"
grep -c '^std::string HeaderValue' extracted.inc >/dev/null || { echo "HeaderValue missing"; exit 1; }
