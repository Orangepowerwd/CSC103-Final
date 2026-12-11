#!/usr/bin/env bash
# Fix linux raylib and CMake in case not working (codespace)

set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${SCRIPT_DIR}/build"

sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    libasound2-dev \
    libgl1-mesa-dev \
    libglu1-mesa-dev \
    libx11-dev \
    libxcursor-dev \
    libxi-dev \
    libxinerama-dev \
    libxrandr-dev

rm -rf -- "$BUILD_DIR"
mkdir -p -- "$BUILD_DIR"

printf 'Installed raylib build dependencies and cleared %s\n' "$BUILD_DIR"
