#!/bin/bash

# Piano Editor - Run Script
# Automatically builds (if needed) and runs the piano editor

set -e

echo "🎹 Piano Editor Launcher"
echo "========================"
echo ""

# Check if binary exists
if [ ! -f "piano_editor" ]; then
    echo "Piano editor not found. Building..."
    
    # Check for dependencies
    if ! command -v sdl2-config >/dev/null 2>&1; then
        echo ""
        echo "❌ SDL2 not found!"
        echo ""
        echo "Install SDL2 first:"
        echo "  Ubuntu/Debian: sudo apt-get install libsdl2-dev"
        echo "  Fedora:        sudo dnf install SDL2-devel"
        echo "  Arch:          sudo pacman -S sdl2"
        echo ""
        read -p "Would you like to install SDL2 now? (Ubuntu/Debian) [y/N]: " install_sdl
        
        if [ "$install_sdl" = "y" ] || [ "$install_sdl" = "Y" ]; then
            sudo apt-get update
            sudo apt-get install -y libsdl2-dev build-essential
        else
            echo "Cannot build without SDL2. Exiting."
            exit 1
        fi
    fi
    
    # Build
    echo ""
    echo "Building piano editor..."
    if [ -f "Makefile" ]; then
        make
    else
        g++ -std=c++17 -O2 -Wall piano_editor.cpp -o piano_editor -lSDL2 -lm
    fi
    
    if [ ! -f "piano_editor" ]; then
        echo "❌ Build failed!"
        exit 1
    fi
    
    echo "✅ Build successful!"
fi

# Make sure it's executable
chmod +x piano_editor

echo ""
echo "🎵 Starting Piano Editor..."
echo ""
echo "Controls:"
echo "  SPACE    - Play/Pause"
echo "  R        - Reset playback"
echo "  UP/DOWN  - Adjust speed"
echo "  Click    - Play individual keys"
echo "  ESC      - Quit"
echo ""
echo "Press Ctrl+C to stop"
echo ""

# Run with any provided arguments
./piano_editor "$@"
