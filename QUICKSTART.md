# 🚀 Quick Start Guide - Piano Editor

## Super Quick Start (3 Steps)

### Step 1: Install Dependencies
```bash
./build.sh
# Choose option 2 (Install dependencies)
```

### Step 2: Build
```bash
./build.sh
# Choose option 3 (Build project)
```

### Step 3: Run!
```bash
./piano_editor
```

## Alternative: One-Command Build

```bash
# Build and create distribution package
./build.sh package

# Or just build
./build.sh build

# Or build and run
./build.sh run
```

## Manual Build (Without Script)

```bash
# 1. Install SDL2
sudo apt-get update && sudo apt-get install libsdl2-dev

# 2. Compile
make

# 3. Run
./piano_editor
```

## 🎹 First Use

When you run the piano editor:
1. A window will open showing the 88-key piano
2. The waterfall visualization is above the keys
3. A demo MIDI will start playing automatically

## ⌨️ Essential Controls

- **SPACE**: Start/Stop playback
- **R**: Restart from beginning
- **UP/DOWN**: Speed up/slow down
- **Click keys**: Play individual notes
- **ESC**: Quit

## 📁 Loading Your Own MIDI Files

```bash
./piano_editor your_song.mid
```

## 🎯 What You'll See

```
┌─────────────────────────────────────────┐
│                                         │
│         WATERFALL VISUALIZATION         │
│           (Notes falling down)          │
│                                         │
├─────────────────────────────────────────┤
│  ▓▓ ▓▓▓   ▓▓ ▓▓ ▓▓▓   ▓▓ ▓▓▓           │
│ ┌┬┐┌┬┬┬┐ ┌┬┬┐┌┬┬┬┬┐ ┌┬┬┐┌┬┬┬┐         │
│ ││││││││ │││││││││││ ││││││││││         │
│ └┴┘└┴┴┴┘ └┴┴┘└┴┴┴┴┘ └┴┴┘└┴┴┴┘         │
│    88-KEY PIANO KEYBOARD                │
└─────────────────────────────────────────┘
```

## 🔧 Troubleshooting

### "SDL2 not found"
```bash
./build.sh
# Choose option 2 to install dependencies
```

### "Command not found: ./build.sh"
```bash
chmod +x build.sh
./build.sh
```

### "Window doesn't open"
Check if you're in a graphical environment:
```bash
echo $DISPLAY
# Should show something like :0 or :1
```

For WSL users:
```bash
# Install X server (VcXsrv or Xming)
export DISPLAY=:0
./piano_editor
```

## 📦 Creating Distribution Package

```bash
./build.sh package
```

This creates:
- `piano_editor_linux_YYYYMMDD.zip`
- `piano_editor_linux_YYYYMMDD.tar.gz`

Share either file with others!

## 🎓 Next Steps

1. Try loading different MIDI files
2. Experiment with playback speed
3. Click on keys to play notes manually
4. Check the full README.md for customization options

## 💡 Pro Tips

- Hold down multiple keys to play chords
- Use UP/DOWN arrows to practice at different speeds
- The waterfall shows upcoming notes - great for learning!
- Middle C (C4) is the 40th white key from the left

## 🆘 Need Help?

1. Read the full README.md
2. Check that SDL2 is installed: `sdl2-config --version`
3. Verify compilation: `g++ --version` (should be 7.0+)
4. Make sure you're on Linux (Ubuntu, Debian, Fedora, Arch, etc.)

---

**Ready to make music! 🎵**
