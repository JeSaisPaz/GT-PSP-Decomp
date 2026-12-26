#!/usr/bin/env bash
# Cross-compile check for the Win32 handle-relative fs sandbox branch.
# Usage: MINGW_CXX=x86_64-w64-mingw32-g++ runtime/mod/tests/mingw_fs_compile_check.sh
set -euo pipefail
cxx=${MINGW_CXX:-x86_64-w64-mingw32-g++}
root=$(cd "$(dirname "$0")/../../.." && pwd)
out=${TMPDIR:-/tmp}/gtts_unsafe_fs_mingw.o
"$cxx" -std=c++20 -Wall -Wextra -I"$root/runtime" -c \
  "$root/runtime/mod/api/gtts_unsafe_fs.cpp" -o "$out"
echo "mingw fs cross-compile: PASS ($out)"
