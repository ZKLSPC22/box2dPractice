#!/usr/bin/env bash
set -euo pipefail

# Repo root
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$ROOT/step_cpp/build"

echo "[1/3] Configuring C++ build (cmake) ..."
cmake -S "$ROOT/step_cpp" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release >/dev/null

echo "[2/3] Building C++ bindings ..."
cmake --build "$BUILD_DIR" -j"$(nproc)"

echo "[3/3] Running python/main.py ..."
exec python3 "$ROOT/python/main.py"


