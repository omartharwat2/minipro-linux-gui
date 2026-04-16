################################################################################
# Copyright (c) 2026 Omar Tharwat (Vartoulo Inc.)
# Licensed under the MIT License. See LICENSE file for details.
# Location: Egypt | Website: vartoulo.com | Whatsapp: +201004992967
################################################################################

#!/bin/bash

# Exit on error
set -e

BUILD_DIR="cmake-build-minsizerel"
TARGET_NAME="minipro-gui"

# Check if we should perform a clean build
# A clean build is recommended if the source directory has moved,
# which causes CMake path mismatch errors.
if [ "$1" == "--clean" ]; then
    echo "--- Cleaning previous build directory ---"
    rm -rf "$BUILD_DIR"
fi

# Create build directory if it doesn't exist
if [ ! -d "$BUILD_DIR" ]; then
    echo "--- Creating build directory and configuring ---"
    cmake -DCMAKE_BUILD_TYPE=MinSizeRel \
          -DCMAKE_MAKE_PROGRAM=ninja \
          -G Ninja \
          -S . \
          -B "$BUILD_DIR"
else
    # If it exists, check if the cache is still valid
    # (CMake usually handles this, but the user's error shows it can fail)
    echo "--- Build directory exists, updating configuration ---"
    cmake -B "$BUILD_DIR"
fi

# Build the project
echo "--- Building $TARGET_NAME ---"
cmake --build "$BUILD_DIR" --target "$TARGET_NAME" -- -j $(nproc)

# Run the application
echo "--- Build successful. Running $TARGET_NAME ---"
if [ -f "./$BUILD_DIR/$TARGET_NAME" ]; then
    ./"$BUILD_DIR"/"$TARGET_NAME"
else
    echo "Error: Binary not found at ./$BUILD_DIR/$TARGET_NAME"
    exit 1
fi
