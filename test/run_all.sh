#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &> /dev/null && pwd)"
cd "$SCRIPT_DIR/.."

rm -rf build && rm -rf results

cmake -B build -DCMAKE_BUILD_TYPE=Debug

cmake --build build
cmake --build build --target check

robot -T --outputdir results integration/main.robot

./test/verify_zero_overhead.sh