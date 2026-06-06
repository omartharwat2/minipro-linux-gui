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

if [ "$1" == "build" ]; then
    echo "--- Removing previously installed version (if any) ---"
    rm -f ~/.local/bin/${TARGET_NAME}
    rm -f ~/.local/share/applications/${TARGET_NAME}.desktop
    rm -f ~/.local/share/icons/hicolor/512x512/apps/${TARGET_NAME}.png
fi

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

if [ "$1" == "build" ]; then
    echo "--- Installing $TARGET_NAME ---"
    
    # Create directories
    mkdir -p ~/.local/bin
    mkdir -p ~/.local/share/applications
    mkdir -p ~/.local/share/icons/hicolor/512x512/apps
    
    # Install binary
    cp "./$BUILD_DIR/$TARGET_NAME" ~/.local/bin/
    
    # Install icon
    cp logo.png ~/.local/share/icons/hicolor/512x512/apps/${TARGET_NAME}.png
    
    # Create .desktop file
    cat <<EOF > ~/.local/share/applications/${TARGET_NAME}.desktop
[Desktop Entry]
Type=Application
Name=minipro-gui
Comment=Minipro GUI Application
Exec=$HOME/.local/bin/${TARGET_NAME}
Icon=${TARGET_NAME}
Terminal=false
Categories=Utility;
EOF
    
    # Update desktop database
    if command -v update-desktop-database &> /dev/null; then
        update-desktop-database ~/.local/share/applications || true
    fi
    
    # Update icon cache
    if command -v gtk-update-icon-cache &> /dev/null; then
        gtk-update-icon-cache -f -t ~/.local/share/icons/hicolor || true
    fi
    
    echo "--- Installation complete. You can now run $TARGET_NAME from your application launcher. ---"
else
    # Run the application
    echo "--- Build successful. Running $TARGET_NAME ---"
    if [ -f "./$BUILD_DIR/$TARGET_NAME" ]; then
        ./"$BUILD_DIR"/"$TARGET_NAME"
    else
        echo "Error: Binary not found at ./$BUILD_DIR/$TARGET_NAME"
        exit 1
    fi
fi
