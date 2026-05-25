#!/bin/bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$ROOT/build"
QT="${CMAKE_PREFIX_PATH:-/root/Qt/6.10.2/gcc_arm64}"

cmake -S "$ROOT" -B "$BUILD" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="$QT"

cmake --build "$BUILD" -j"$(nproc)"
