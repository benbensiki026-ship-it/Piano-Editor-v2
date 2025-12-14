#!/bin/bash

# Piano Editor Build Script
# Automates building and packaging

set -e

echo "╔════════════════════════════════════════════════╗"
echo "║   Piano Editor - Build & Package Script       ║"
echo "╚════════════════════════════════════════════════╝"
echo ""

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Check if SDL2 is installed
check_sdl2() {
    echo -e "${YELLOW}Checking for SDL2...${NC}"
    if command -v sdl2-config >/dev/null 2>&1; then
        VERSION=$(sdl2-config --version)
        echo -e "${GREEN}✓ SDL2 found (version $VERSION)${NC}"
        return 0
    else
        echo -e "${RED}✗ SDL2 not found${NC}"
        return 1
    fi
}

# Install dependencies
install_deps() {
    echo -e "${YELLOW}Installing SDL2 dependencies...${NC}"
    
    if command -v apt-get >/dev/null 2>&1; then
        sudo apt-get update
        sudo apt-get install -y libsdl2-dev build-essential
    elif command -v dnf >/dev/null 2>&1; then
        sudo dnf install -y SDL2-devel gcc-c++ make
    elif command -v pacman >/dev/null 2>&1; then
        sudo pacman -S --noconfirm sdl2 base-devel
    else
        echo -e "${RED}Could not detect package manager. Please install SDL2 manually.${NC}"
        exit 1
    fi
    
    echo -e "${GREEN}✓ Dependencies installed${NC}"
}

# Build the project
build_project() {
    echo -e "${YELLOW}Building Piano Editor...${NC}"
    
    if [ -f "Makefile" ]; then
        make clean 2>/dev/null || true
        make
    else
        g++ -std=c++17 -O2 -Wall piano_editor.cpp -o piano_editor -lSDL2 -lm
    fi
    
    if [ -f "piano_editor" ]; then
        echo -e "${GREEN}✓ Build successful!${NC}"
        return 0
    else
        echo -e "${RED}✗ Build failed${NC}"
        return 1
    fi
}

# Create ZIP package
create_package() {
    echo -e "${YELLOW}Creating package...${NC}"
    
    PKG_NAME="piano_editor_linux_$(date +%Y%m%d)"
    PKG_DIR="${PKG_NAME}"
    
    # Create package directory
    rm -rf "${PKG_DIR}" "${PKG_NAME}.zip" "${PKG_NAME}.tar.gz" 2>/dev/null || true
    mkdir -p "${PKG_DIR}"
    
    # Copy files
    cp piano_editor "${PKG_DIR}/"
    cp README.md "${PKG_DIR}/"
    cp Makefile "${PKG_DIR}/"
    cp piano_editor.cpp "${PKG_DIR}/"
    [ -f CMakeLists.txt ] && cp CMakeLists.txt "${PKG_DIR}/"
    
    # Create run script
    cat > "${PKG_DIR}/run.sh" << 'EOF'
#!/bin/bash
echo "Starting Piano Editor..."
echo ""
echo "Controls:"
echo "  SPACE    - Play/Pause"
echo "  R        - Reset"
echo "  UP/DOWN  - Adjust speed"
echo "  ESC      - Quit"
echo ""
./piano_editor "$@"
EOF
    chmod +x "${PKG_DIR}/run.sh"
    
    # Create install script
    cat > "${PKG_DIR}/install.sh" << 'EOF'
#!/bin/bash
echo "Piano Editor Installation"
echo "========================"
echo ""

# Check for SDL2
if ! command -v sdl2-config >/dev/null 2>&1; then
    echo "SDL2 not found. Installing dependencies..."
    
    if command -v apt-get >/dev/null 2>&1; then
        sudo apt-get update
        sudo apt-get install -y libsdl2-dev
    elif command -v dnf >/dev/null 2>&1; then
        sudo dnf install -y SDL2-devel
    elif command -v pacman >/dev/null 2>&1; then
        sudo pacman -S --noconfirm sdl2
    fi
fi

echo ""
echo "Installation complete!"
echo "Run with: ./run.sh"
EOF
    chmod +x "${PKG_DIR}/install.sh"
    
    # Create ZIP
    zip -r "${PKG_NAME}.zip" "${PKG_DIR}/"
    
    # Create tar.gz
    tar -czf "${PKG_NAME}.tar.gz" "${PKG_DIR}/"
    
    echo -e "${GREEN}✓ Packages created:${NC}"
    echo "  - ${PKG_NAME}.zip"
    echo "  - ${PKG_NAME}.tar.gz"
    
    # Show size
    echo ""
    echo "Package sizes:"
    ls -lh "${PKG_NAME}.zip" | awk '{print "  ZIP:    " $5}'
    ls -lh "${PKG_NAME}.tar.gz" | awk '{print "  TAR.GZ: " $5}'
}

# Main menu
show_menu() {
    echo ""
    echo "Select an option:"
    echo "  1) Check dependencies"
    echo "  2) Install dependencies"
    echo "  3) Build project"
    echo "  4) Build and create package"
    echo "  5) Run piano editor"
    echo "  6) Clean build files"
    echo "  0) Exit"
    echo ""
    read -p "Choice: " choice
    
    case $choice in
        1)
            check_sdl2
            ;;
        2)
            install_deps
            ;;
        3)
            build_project
            ;;
        4)
            if ! check_sdl2; then
                read -p "SDL2 not found. Install now? (y/n): " install
                if [ "$install" = "y" ]; then
                    install_deps
                fi
            fi
            build_project && create_package
            ;;
        5)
            if [ ! -f "piano_editor" ]; then
                echo "Piano editor not built. Building now..."
                build_project
            fi
            ./piano_editor
            ;;
        6)
            make clean 2>/dev/null || rm -f piano_editor
            rm -rf piano_editor_linux_* build/
            echo -e "${GREEN}✓ Cleaned${NC}"
            ;;
        0)
            echo "Goodbye!"
            exit 0
            ;;
        *)
            echo -e "${RED}Invalid choice${NC}"
            ;;
    esac
}

# If arguments provided, run accordingly
if [ $# -gt 0 ]; then
    case "$1" in
        "build")
            check_sdl2 || install_deps
            build_project
            ;;
        "package")
            check_sdl2 || install_deps
            build_project && create_package
            ;;
        "clean")
            make clean 2>/dev/null || rm -f piano_editor
            rm -rf piano_editor_linux_* build/
            echo -e "${GREEN}✓ Cleaned${NC}"
            ;;
        "run")
            if [ ! -f "piano_editor" ]; then
                build_project
            fi
            ./piano_editor "${@:2}"
            ;;
        *)
            echo "Usage: $0 [build|package|clean|run]"
            exit 1
            ;;
    esac
else
    # Interactive mode
    while true; do
        show_menu
    done
fi
