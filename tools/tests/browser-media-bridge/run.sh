#!/bin/bash
# Runs the Origin-boundary tests against the mod's own HeaderValue, natively.
#
# extract.sh pulls the real functions out of browser-media-bridge.wh.cpp by
# line range rather than copying them, so these tests cannot drift away from
# the code they are meant to be testing. Breaking HeaderValue breaks this.
set -e
cd "$(dirname "$0")"
./extract.sh
g++ -std=c++17 -Wall -Wextra -o test_header test_header.cpp
./test_header
