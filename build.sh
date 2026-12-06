#!/bin/bash
set -euxo pipefail
cd "$(dirname "$0")"

CC=clang
CFLAGS="-std=c11 -g -O0 -Wall -Wextra -DLOG_USE_COLOR"
INCLUDES="-Iexternal/glfw/include -Iexternal/log.c/src -Iinclude/"
SOURCES="src/main.c src/window.c external/log.c/src/log.c"
LIBS="build/glfw/src/libglfw3.a -lm -lOpenGL"
GLFW_FLAGS="-DCMAKE_C_COMPILER=$CC -DCMAKE_BUILD_TYPE=Release
            -DGLFW_BUILD_EXAMPLES=OFF -DGLFW_BUILD_TESTS=OFF -DGLFW_BUILD_DOCS=OFF"

if [ "${1:-}" = clean ]; then
    rm -rf build
    exit
fi

glfw_commit=$(git -C external/glfw rev-parse HEAD)
if [ "$(cat build/glfw/.commit 2>/dev/null)" != "$glfw_commit" ]; then
    rm -rf build/glfw
    cmake -S external/glfw -B build/glfw $GLFW_FLAGS
    cmake --build build/glfw --parallel
    echo "$glfw_commit" > build/glfw/.commit
fi

$CC $CFLAGS $INCLUDES $SOURCES $LIBS -o build/donkthesia
