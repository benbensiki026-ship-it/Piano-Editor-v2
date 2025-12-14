# 📥 Installation Guide - Piano Editor

Complete installation guide for the 88-Key Piano Editor with MIDI support and Waterfall visualization.

## Table of Contents
1. [System Requirements](#system-requirements)
2. [Automatic Installation](#automatic-installation)
3. [Manual Installation](#manual-installation)
4. [Distribution-Specific Instructions](#distribution-specific-instructions)
5. [Verification](#verification)
6. [Troubleshooting](#troubleshooting)

---

## System Requirements

### Minimum Requirements
- **OS**: Linux (Ubuntu 20.04+, Debian 10+, Fedora 32+, Arch Linux)
- **CPU**: Any x86_64 or ARM64 processor
- **RAM**: 256 MB minimum (512 MB recommended)
- **Display**: X11 or Wayland with OpenGL support
- **Disk Space**: 50 MB

### Software Requirements
- C++ compiler with C++17 support (g++ 7.0+ or clang++ 5.0+)
- SDL2 development libraries (version 2.0.0 or higher)
- Make (optional, for using Makefile)
- CMake (optional, version 3.10+)

---

## Automatic Installation

### Option 1: Using Build Script (Recommended)

The easiest way to install:

```bash
# Make build script executable
chmod +x build.sh

# Run interactive installer
./build.sh
```

Then select:
- **Option 2**: Install dependencies
- **Option 3**: Build project

### Option 2: One-Command Install

```bash
./build.sh package
```

This will:
1. Check for dependencies
2. Offer to install missing dependencies
3. Build the project
4. Create distribution packages

---

## Manual Installation

### Step 1: Install Dependencies

#### Ubuntu / Debian / Linux Mint
```bash
sudo apt-get update
sudo apt-get install -y libsdl2-dev build-essential
```

#### Fedora / RHEL / CentOS
```bash
sudo dnf install -y SDL2-devel gcc-c++ make
```

#### Arch Linux / Manjaro
```bash
sudo pacman -S --noconfirm sdl2 base-devel
```

#### openSUSE
```bash
sudo zypper install libSDL2-devel gcc-c++ make
```

### Step 2: Build the Project

#### Method A: Using Make (Recommended)
```bash
make clean  # Clean previous builds
make        # Build the project
```

#### Method B: Using CMake
```bash
mkdir build
cd build
cmake ..
make
```

#### Method C: Direct Compilation
```bash
g++ -std=c++17 -O2 -Wall piano_editor.cpp -o piano_editor -lSDL2 -lm
```

### Step 3: Verify Installation
```bash
./piano_editor
```

---

## Distribution-Specific Instructions

### Ubuntu 24.04 LTS (Noble)
```bash
# Install dependencies
sudo apt update
sudo apt install libsdl2-dev g++ make -y

# Build
make

# Run
./piano_editor
```

### Ubuntu 22.04 LTS (Jammy)
```bash
sudo apt update
sudo apt install libsdl2-dev build-essential -y
make && ./piano_editor
```

### Debian 12 (Bookworm)
```bash
sudo apt update
sudo apt install libsdl2-dev build-essential -y
make && ./piano_editor
```

### Fedora 40
```bash
sudo dnf install SDL2-devel gcc-c++ make -y
make && ./piano_editor
```

### Arch Linux
```bash
sudo pacman -Syu
sudo pacman -S sdl2 base-devel --noconfirm
make && ./piano_editor
```

### Pop!_OS 22.04
```bash
sudo apt update
sudo apt install libsdl2-dev build-essential -y
make && ./piano_editor
```

---

## Verification

### Check SDL2 Installation
```bash
sdl2-config --version
```
Expected output: `2.x.x` (e.g., 2.30.0)

### Check Compiler
```bash
g++ --version
```
Expected: g++ 7.0 or higher

### Test Build
```bash
# Should compile without errors
make

# Should exist and be executable
ls -la piano_editor

# Should show executable permissions
file piano_editor
```

### Test Run
```bash
./piano_editor
```

You should see:
1. Window opens with piano keyboard
2. Waterfall visualization above keys
3. No error messages in terminal

---

## Troubleshooting

### Problem: "SDL2 not found"

**Solution 1**: Install SDL2 development package
```bash
# Ubuntu/Debian
sudo apt-get install libsdl2-dev

# Fedora
sudo dnf install SDL2-devel

# Arch
sudo pacman -S sdl2
```

**Solution 2**: Verify installation
```bash
# Check if SDL2 is installed
dpkg -l | grep libsdl2-dev  # Ubuntu/Debian
rpm -qa | grep SDL2-devel   # Fedora
pacman -Q sdl2              # Arch
```

### Problem: "Command not found: make"

**Solution**: Install build tools
```bash
# Ubuntu/Debian
sudo apt-get install build-essential

# Fedora
sudo dnf install make gcc-c++

# Arch
sudo pacman -S base-devel
```

### Problem: Compilation errors about C++17

**Solution**: Update compiler
```bash
# Check current version
g++ --version

# If < 7.0, update:
# Ubuntu/Debian
sudo apt-get install g++-11

# Then compile with specific version:
g++-11 -std=c++17 -O2 piano_editor.cpp -o piano_editor -lSDL2 -lm
```

### Problem: "undefined reference to SDL_*"

**Solution**: Ensure SDL2 is linked properly
```bash
# Check if SDL2 libraries are present
ldconfig -p | grep SDL2

# Compile with explicit library path if needed
g++ -std=c++17 -O2 piano_editor.cpp -o piano_editor -lSDL2 -lm -Wl,-rpath,/usr/lib/x86_64-linux-gnu
```

### Problem: Window doesn't open

**Solution 1**: Check display variable
```bash
echo $DISPLAY
# Should show :0 or :1
```

**Solution 2**: For WSL users
```bash
# Install X server on Windows (VcXsrv or Xming)
export DISPLAY=:0
./piano_editor
```

**Solution 3**: Try different video driver
```bash
SDL_VIDEODRIVER=x11 ./piano_editor
```

### Problem: Permission denied

**Solution**: Make executable
```bash
chmod +x piano_editor
chmod +x build.sh
```

---

## Advanced Installation Options

### Installing to System Path

```bash
# Build the project
make

# Copy to system binary directory
sudo cp piano_editor /usr/local/bin/

# Now you can run from anywhere
piano_editor
```

### Creating .desktop Entry (GUI Launcher)

```bash
# Create desktop entry
cat > ~/.local/share/applications/piano-editor.desktop << EOF
[Desktop Entry]
Version=1.0
Type=Application
Name=Piano Editor
Comment=88-Key Piano with MIDI and Waterfall
Exec=/usr/local/bin/piano_editor
Icon=piano
Terminal=false
Categories=AudioVideo;Audio;
EOF

# Update desktop database
update-desktop-database ~/.local/share/applications/
```

### Building with Debug Symbols

```bash
# For debugging
g++ -std=c++17 -g -Wall piano_editor.cpp -o piano_editor_debug -lSDL2 -lm

# Run with debugger
gdb ./piano_editor_debug
```

---

## Uninstallation

### Remove Binary
```bash
# If installed to system
sudo rm /usr/local/bin/piano_editor

# If in current directory
rm piano_editor

# Remove build files
make clean
```

### Remove Dependencies (Optional)

**Warning**: Only do this if you're not using SDL2 for other applications!

```bash
# Ubuntu/Debian
sudo apt-get remove libsdl2-dev

# Fedora
sudo dnf remove SDL2-devel

# Arch
sudo pacman -R sdl2
```

---

## Additional Resources

### SDL2 Documentation
- Official: https://wiki.libsdl.org/
- Installation: https://wiki.libsdl.org/Installation

### Compiler Information
- GCC: https://gcc.gnu.org/
- Clang: https://clang.llvm.org/

### Getting Help
1. Check error messages carefully
2. Verify all dependencies are installed
3. Make sure you're on a supported Linux distribution
4. Check SDL2 version: `sdl2-config --version`
5. Verify compiler version: `g++ --version`

---

## Installation Checklist

- [ ] Linux system with X11 or Wayland
- [ ] C++ compiler installed (g++ or clang++)
- [ ] SDL2 development libraries installed
- [ ] Make or CMake installed (optional)
- [ ] Source files downloaded
- [ ] Build script executable (`chmod +x build.sh`)
- [ ] Project compiled successfully
- [ ] Program runs without errors
- [ ] Window opens with piano keyboard
- [ ] Waterfall visualization visible

---

## Next Steps After Installation

1. Read `QUICKSTART.md` for basic usage
2. Read `README.md` for full documentation
3. Try loading a MIDI file: `./piano_editor song.mid`
4. Explore customization options in the source code
5. Create your own MIDI files to visualize

---

**Installation complete! Enjoy your Piano Editor!** 🎹
