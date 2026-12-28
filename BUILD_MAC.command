#!/bin/bash
set -e
cd "$(dirname "$0")"
if ! xcode-select -p >/dev/null 2>&1; then echo "Install Xcode Command Line Tools: xcode-select --install"; exit 1; fi
if ! command -v cmake >/dev/null 2>&1; then echo "Install CMake (Homebrew: brew install cmake)"; exit 1; fi
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --config Release --target Vintage560_VST3 Vintage560_AU -j
printf '\nBuild finished. VST3/AU are in build/Vintage560_artefacts/Release/\n'
