# 🎹 Piano Editor - 88 Keys with MIDI & Waterfall Visualization

A feature-rich piano editor written in C++ with SDL2, supporting 88 keys, MIDI import, waterfall visualization, and interactive playback.

## ✨ Features

### Core Features
- **88-Key Piano Keyboard** - Full piano range from A0 to C8
- **Accurate Key Positioning** - Proper white and black key layout matching real pianos
- **MIDI File Import** - Load and play MIDI files
- **Waterfall Visualization** - Beautiful falling notes display
- **Interactive Playback** - Play, pause, and control playback speed
- **Click-to-Play** - Click any key to play individual notes
- **Real-time Note Display** - See which keys are being played

### Piano Key Layout
Based on standard 88-key piano dimensions:
- **52 white keys**
- **36 black keys**
- White key width: 15 pixels
- Black key width: 10 pixels
- Proper positioning following the pattern: 2 black keys, gap, 3 black keys, gap (repeating)
- Range: A0 (MIDI note 21) to C8 (MIDI note 108)

### Waterfall Features
- Scrolling note visualization
- Adjustable scroll speed
- Color-coded by velocity
- Real-time synchronization with keyboard

## 🛠️ Requirements

### System Requirements
- Linux PC (Ubuntu, Debian, Fedora, Arch, etc.)
- C++ compiler (g++ or clang++)
- SDL2 development libraries

### Dependencies
- SDL2 (>= 2.0)
- C++17 compatible compiler

## 📦 Installation

### Option 1: Quick Install (Recommended)

```bash
# Install dependencies
make install-deps

# Build the project
make

# Run the piano editor
./piano_editor
```

### Option 2: Manual Installation

1. Install SDL2:
```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install libsdl2-dev

# Fedora
sudo dnf install SDL2-devel

# Arch Linux
sudo pacman -S sdl2
```

2. Compile:
```bash
g++ -std=c++17 -O2 piano_editor.cpp -o piano_editor -lSDL2 -lm
```

3. Run:
```bash
./piano_editor [optional_midi_file.mid]
```

### Option 3: Using CMake

```bash
mkdir build
cd build
cmake ..
make
./bin/piano_editor
```

## 🎮 Controls

| Key/Action | Function |
|------------|----------|
| **SPACE** | Play/Pause MIDI playback |
| **R** | Reset playback to beginning |
| **UP Arrow** | Increase playback speed |
| **DOWN Arrow** | Decrease playback speed |
| **Left Click** | Click on piano keys to play notes |
| **ESC** | Quit application |

## 🎵 MIDI Import

### Loading MIDI Files

1. **Command Line:**
```bash
./piano_editor your_song.mid
```

2. **Supported Features:**
   - Standard MIDI Files (SMF)
   - Multiple tracks
   - Note velocity
   - Tempo changes
   - Duration information

### Demo Mode
If no MIDI file is provided, the editor automatically generates a C major scale for demonstration.

## 🎨 Customization

### Colors
Edit the color values in `piano_editor.cpp`:

```cpp
// White keys
SDL_Color whiteKeyColor = {255, 255, 255, 255};
SDL_Color whiteKeyPressedColor = {100, 200, 255, 255};

// Black keys
SDL_Color blackKeyColor = {30, 30, 30, 255};
SDL_Color blackKeyPressedColor = {50, 150, 255, 255};

// Background
SDL_Color backgroundColor = {20, 20, 30, 255};

// Waterfall notes
SDL_Color waterfallNoteColor = {100, 255, 100, 200};
```

### Piano Key Dimensions
Adjust the key sizes:

```cpp
const int whiteKeyWidth = 15;
const int whiteKeyHeight = 100;
const int blackKeyWidth = 10;
const int blackKeyHeight = 60;
```

### Waterfall Settings
Modify the visualization:

```cpp
const int waterfallHeight = 400;
const double noteScrollSpeed = 100.0; // pixels per second
```

## 📐 Piano Key Layout Reference

### 88-Key Piano Structure
The piano keyboard follows this repeating pattern:

```
Pattern per octave: C C# D D# E F F# G G# A A# B
                    W B  W B  W W B  W B  W B  W

W = White key
B = Black key
```

### Full 88-Key Range
```
A0 A#0 B0 | C1 C#1 D1 D#1 E1 F1 F#1 G1 G#1 A1 A#1 B1 | ... | C8
```

**Key Facts:**
- First key: A0 (MIDI 21)
- Last key: C8 (MIDI 108)
- Middle C: C4 (MIDI 60) - approximately in the center
- Total keys: 88 (52 white + 36 black)

## 🔧 Advanced Usage

### Adding Custom MIDI Parser
To use a full-featured MIDI library:

1. Install midifile library:
```bash
git clone https://github.com/craigsapp/midifile
cd midifile
make
```

2. Integrate into your project:
```cpp
#include "MidiFile.h"

MidiFile midifile;
midifile.read("yourfile.mid");
// Parse tracks and events
```

### Audio Output
To add actual sound output, integrate with:
- **RtMidi** - For MIDI output
- **FluidSynth** - For software synthesis
- **PortAudio** - For audio streaming

Example with FluidSynth:
```bash
sudo apt-get install libfluidsynth-dev
```

## 📦 Building a ZIP Package

Create a distributable ZIP file:

```bash
# Create package directory
mkdir -p piano_editor_package
cp piano_editor piano_editor_package/
cp README.md piano_editor_package/
cp Makefile piano_editor_package/

# Create ZIP
zip -r piano_editor.zip piano_editor_package/

# Or use tar.gz
tar -czf piano_editor.tar.gz piano_editor_package/
```

## 🐛 Troubleshooting

### SDL2 Not Found
```bash
# Verify SDL2 is installed
sdl2-config --version

# If not found, install:
sudo apt-get install libsdl2-dev
```

### Compilation Errors
```bash
# Ensure you have a C++17 compiler
g++ --version  # Should be >= 7.0

# Update if needed
sudo apt-get install g++
```

### Window Doesn't Open
- Check SDL2 installation
- Verify display is available (for WSL users, use X server)
- Try running with: `SDL_VIDEODRIVER=x11 ./piano_editor`

## 🎓 Learning Resources

### Piano Key Layout
- Standard 88-key piano: 7¼ octaves (A0 to C8)
- White keys represent natural notes (A, B, C, D, E, F, G)
- Black keys represent sharps/flats (accidentals)
- Pattern repeats every 12 semitones (1 octave)

### MIDI Specification
- **Note On**: Key pressed (144 + channel, note, velocity)
- **Note Off**: Key released (128 + channel, note, velocity)
- **Note Range**: 0-127 (88-key piano uses 21-108)
- **Velocity**: 0-127 (volume/intensity)

## 📝 Future Enhancements

Potential features to add:
- [ ] Audio synthesis/playback
- [ ] Recording mode (capture user input)
- [ ] Multi-track MIDI support
- [ ] Export to MIDI
- [ ] Customizable key bindings
- [ ] Visual themes
- [ ] Sustain pedal support
- [ ] Metronome
- [ ] Sheet music display
- [ ] MIDI device input support

## 📄 License

This project is provided as-is for educational and personal use.

## 🤝 Contributing

Feel free to fork and improve! Suggested improvements:
1. Better MIDI parsing
2. Audio synthesis
3. Recording features
4. More visualization effects
5. Performance optimizations

## 📧 Support

For issues or questions:
1. Check the Troubleshooting section
2. Verify all dependencies are installed
3. Ensure you're on a Linux system
4. Check SDL2 version compatibility

## 🎉 Credits

- SDL2 Library: https://www.libsdl.org/
- MIDI File Format Reference: https://www.midi.org/
- Piano key layout based on standard 88-key acoustic piano specifications

---

**Enjoy making music with your new Piano Editor!** 🎹🎵
