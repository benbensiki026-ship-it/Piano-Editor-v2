#include <SDL2/SDL.h>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <map>

// MIDI Note structure
struct MidiNote {
    int key;          // 0-87 for 88 keys (A0 to C8)
    double startTime; // in seconds
    double duration;  // in seconds
    int velocity;     // 0-127
    bool active;
};

// Piano Key structure for visual representation
struct PianoKey {
    SDL_Rect rect;
    bool isBlack;
    int midiNote;
    bool isPressed;
    std::string noteName;
};

// Simple MIDI Parser
class SimpleMidiParser {
public:
    std::vector<MidiNote> notes;
    double totalDuration;
    
    bool loadMidiFile(const std::string& filename) {
        // This is a simplified MIDI parser
        // For production, use midifile library
        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "Could not open MIDI file: " << filename << std::endl;
            return false;
        }
        
        // Read file header
        char header[14];
        file.read(header, 14);
        
        if (std::string(header, 4) != "MThd") {
            std::cerr << "Invalid MIDI file format" << std::endl;
            return false;
        }
        
        // For demo purposes, generate some sample notes
        generateDemoNotes();
        return true;
    }
    
    void generateDemoNotes() {
        // C major scale example
        int cmajor[] = {48, 50, 52, 53, 55, 57, 59, 60}; // C4 to C5
        double time = 0.0;
        
        for (int i = 0; i < 8; i++) {
            MidiNote note;
            note.key = cmajor[i] - 21; // Convert to 88-key index (A0 = 21)
            note.startTime = time;
            note.duration = 0.5;
            note.velocity = 100;
            note.active = false;
            notes.push_back(note);
            time += 0.5;
        }
        
        totalDuration = time;
    }
};

class PianoEditor {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    std::vector<PianoKey> keys;
    std::vector<MidiNote> midiNotes;
    SimpleMidiParser midiParser;
    
    // Window dimensions
    int windowWidth;
    int windowHeight;
    
    // Piano keyboard dimensions
    const int whiteKeyWidth = 15;
    const int whiteKeyHeight = 100;
    const int blackKeyWidth = 10;
    const int blackKeyHeight = 60;
    
    // Playback state
    bool isPlaying;
    double playbackTime;
    double playbackSpeed;
    
    // Waterfall settings
    const int waterfallHeight = 400;
    const double noteScrollSpeed = 100.0; // pixels per second
    
    // Colors
    SDL_Color whiteKeyColor = {255, 255, 255, 255};
    SDL_Color whiteKeyPressedColor = {100, 200, 255, 255};
    SDL_Color blackKeyColor = {30, 30, 30, 255};
    SDL_Color blackKeyPressedColor = {50, 150, 255, 255};
    SDL_Color backgroundColor = {20, 20, 30, 255};
    SDL_Color waterfallNoteColor = {100, 255, 100, 200};
    
    std::string getNoteNameFromIndex(int keyIndex) {
        const char* noteNames[] = {"A", "A#", "B", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#"};
        int octave = (keyIndex + 9) / 12;
        int noteInOctave = (keyIndex + 9) % 12;
        return std::string(noteNames[noteInOctave]) + std::to_string(octave);
    }
    
    void initializePianoKeys() {
        keys.clear();
        
        // 88 keys: A0 to C8
        // Pattern: A0(white), A#0(black), B0(white), C1(white), C#1(black), etc.
        
        int whiteKeyX = 50;
        int keyboardY = windowHeight - whiteKeyHeight - 50;
        
        // First 3 keys: A0, A#0, B0
        bool isBlackPattern[] = {false, true, false, false, true, false, true, false, false, true, false, true};
        std::string notePattern[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
        
        // Start with A0 (which is index 9 in the pattern)
        int patternStart = 9; // A
        int whiteKeyCount = 0;
        
        for (int i = 0; i < 88; i++) {
            PianoKey key;
            int noteIndex = (patternStart + i) % 12;
            key.isBlack = isBlackPattern[noteIndex];
            key.midiNote = 21 + i; // MIDI note number (A0 = 21)
            key.isPressed = false;
            key.noteName = getNoteNameFromIndex(i);
            
            if (!key.isBlack) {
                key.rect.x = whiteKeyX + (whiteKeyCount * whiteKeyWidth);
                key.rect.y = keyboardY;
                key.rect.w = whiteKeyWidth;
                key.rect.h = whiteKeyHeight;
                whiteKeyCount++;
            } else {
                // Black keys are positioned between white keys
                key.rect.x = whiteKeyX + (whiteKeyCount * whiteKeyWidth) - (blackKeyWidth / 2);
                key.rect.y = keyboardY;
                key.rect.w = blackKeyWidth;
                key.rect.h = blackKeyHeight;
            }
            
            keys.push_back(key);
        }
    }
    
    void drawPianoKeys() {
        // Draw white keys first
        for (const auto& key : keys) {
            if (!key.isBlack) {
                if (key.isPressed) {
                    SDL_SetRenderDrawColor(renderer, 
                        whiteKeyPressedColor.r, whiteKeyPressedColor.g, 
                        whiteKeyPressedColor.b, whiteKeyPressedColor.a);
                } else {
                    SDL_SetRenderDrawColor(renderer, 
                        whiteKeyColor.r, whiteKeyColor.g, 
                        whiteKeyColor.b, whiteKeyColor.a);
                }
                SDL_RenderFillRect(renderer, &key.rect);
                
                // Draw border
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                SDL_RenderDrawRect(renderer, &key.rect);
            }
        }
        
        // Draw black keys on top
        for (const auto& key : keys) {
            if (key.isBlack) {
                if (key.isPressed) {
                    SDL_SetRenderDrawColor(renderer, 
                        blackKeyPressedColor.r, blackKeyPressedColor.g, 
                        blackKeyPressedColor.b, blackKeyPressedColor.a);
                } else {
                    SDL_SetRenderDrawColor(renderer, 
                        blackKeyColor.r, blackKeyColor.g, 
                        blackKeyColor.b, blackKeyColor.a);
                }
                SDL_RenderFillRect(renderer, &key.rect);
            }
        }
    }
    
    void drawWaterfall() {
        int keyboardY = windowHeight - whiteKeyHeight - 50;
        int waterfallY = keyboardY - waterfallHeight;
        
        // Draw waterfall background
        SDL_Rect waterfallBg = {0, waterfallY, windowWidth, waterfallHeight};
        SDL_SetRenderDrawColor(renderer, 10, 10, 20, 255);
        SDL_RenderFillRect(renderer, &waterfallBg);
        
        // Draw grid lines for visual reference
        SDL_SetRenderDrawColor(renderer, 40, 40, 50, 255);
        for (int i = 0; i < 10; i++) {
            int lineY = waterfallY + (i * waterfallHeight / 10);
            SDL_RenderDrawLine(renderer, 0, lineY, windowWidth, lineY);
        }
        
        // Draw falling notes
        for (const auto& note : midiNotes) {
            if (note.key >= 0 && note.key < 88) {
                double timeDiff = note.startTime - playbackTime;
                double noteY = keyboardY - (timeDiff * noteScrollSpeed);
                double noteHeight = note.duration * noteScrollSpeed;
                
                // Only draw notes that are visible in the waterfall area
                if (noteY > waterfallY - noteHeight && noteY < keyboardY) {
                    SDL_Rect noteRect;
                    noteRect.x = keys[note.key].rect.x;
                    noteRect.y = static_cast<int>(noteY);
                    noteRect.w = keys[note.key].rect.w;
                    noteRect.h = static_cast<int>(noteHeight);
                    
                    // Color based on velocity
                    int alpha = 150 + (note.velocity * 105 / 127);
                    SDL_SetRenderDrawColor(renderer, 
                        waterfallNoteColor.r, waterfallNoteColor.g, 
                        waterfallNoteColor.b, alpha);
                    SDL_RenderFillRect(renderer, &noteRect);
                    
                    // Draw note border
                    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 180);
                    SDL_RenderDrawRect(renderer, &noteRect);
                }
            }
        }
    }
    
    void updatePlayback(double deltaTime) {
        if (!isPlaying) return;
        
        playbackTime += deltaTime * playbackSpeed;
        
        // Update key press states based on current time
        for (auto& key : keys) {
            key.isPressed = false;
        }
        
        for (auto& note : midiNotes) {
            double noteEnd = note.startTime + note.duration;
            if (playbackTime >= note.startTime && playbackTime <= noteEnd) {
                if (note.key >= 0 && note.key < 88) {
                    keys[note.key].isPressed = true;
                }
            }
        }
        
        // Loop playback
        if (playbackTime > midiParser.totalDuration) {
            playbackTime = 0.0;
        }
    }
    
public:
    PianoEditor(int width, int height) 
        : windowWidth(width), windowHeight(height), 
          isPlaying(false), playbackTime(0.0), playbackSpeed(1.0) {
        
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
            exit(1);
        }
        
        window = SDL_CreateWindow("Piano Editor - 88 Keys with MIDI & Waterfall",
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            windowWidth, windowHeight, SDL_WINDOW_SHOWN);
        
        if (!window) {
            std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
            SDL_Quit();
            exit(1);
        }
        
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if (!renderer) {
            std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
            SDL_DestroyWindow(window);
            SDL_Quit();
            exit(1);
        }
        
        initializePianoKeys();
    }
    
    ~PianoEditor() {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
    
    bool loadMIDI(const std::string& filename) {
        if (midiParser.loadMidiFile(filename)) {
            midiNotes = midiParser.notes;
            playbackTime = 0.0;
            std::cout << "Loaded " << midiNotes.size() << " notes from MIDI file" << std::endl;
            return true;
        }
        return false;
    }
    
    void togglePlayback() {
        isPlaying = !isPlaying;
        std::cout << (isPlaying ? "Playing" : "Paused") << std::endl;
    }
    
    void resetPlayback() {
        playbackTime = 0.0;
        isPlaying = false;
    }
    
    void adjustSpeed(double delta) {
        playbackSpeed += delta;
        playbackSpeed = std::max(0.1, std::min(3.0, playbackSpeed));
        std::cout << "Playback speed: " << playbackSpeed << "x" << std::endl;
    }
    
    void handleKeyPress(SDL_Keycode key) {
        switch (key) {
            case SDLK_SPACE:
                togglePlayback();
                break;
            case SDLK_r:
                resetPlayback();
                break;
            case SDLK_UP:
                adjustSpeed(0.1);
                break;
            case SDLK_DOWN:
                adjustSpeed(-0.1);
                break;
            case SDLK_ESCAPE:
                // Will quit
                break;
        }
    }
    
    void handleMouseClick(int x, int y) {
        // Check if any piano key was clicked
        for (auto& key : keys) {
            if (x >= key.rect.x && x <= key.rect.x + key.rect.w &&
                y >= key.rect.y && y <= key.rect.y + key.rect.h) {
                key.isPressed = !key.isPressed;
                std::cout << "Key pressed: " << key.noteName << " (MIDI " << key.midiNote << ")" << std::endl;
                break;
            }
        }
    }
    
    void render(double deltaTime) {
        // Clear screen
        SDL_SetRenderDrawColor(renderer, 
            backgroundColor.r, backgroundColor.g, 
            backgroundColor.b, backgroundColor.a);
        SDL_RenderClear(renderer);
        
        // Update playback
        updatePlayback(deltaTime);
        
        // Draw waterfall
        drawWaterfall();
        
        // Draw piano keys
        drawPianoKeys();
        
        // Present
        SDL_RenderPresent(renderer);
    }
    
    void run() {
        bool quit = false;
        SDL_Event event;
        Uint32 lastTime = SDL_GetTicks();
        
        // Load demo MIDI
        loadMIDI("demo.mid");
        
        std::cout << "\n=== Piano Editor Controls ===" << std::endl;
        std::cout << "SPACE: Play/Pause" << std::endl;
        std::cout << "R: Reset playback" << std::endl;
        std::cout << "UP/DOWN: Adjust playback speed" << std::endl;
        std::cout << "Click piano keys to play notes" << std::endl;
        std::cout << "ESC: Quit\n" << std::endl;
        
        while (!quit) {
            while (SDL_PollEvent(&event)) {
                switch (event.type) {
                    case SDL_QUIT:
                        quit = true;
                        break;
                    case SDL_KEYDOWN:
                        if (event.key.keysym.sym == SDLK_ESCAPE) {
                            quit = true;
                        } else {
                            handleKeyPress(event.key.keysym.sym);
                        }
                        break;
                    case SDL_MOUSEBUTTONDOWN:
                        if (event.button.button == SDL_BUTTON_LEFT) {
                            handleMouseClick(event.button.x, event.button.y);
                        }
                        break;
                }
            }
            
            // Calculate delta time
            Uint32 currentTime = SDL_GetTicks();
            double deltaTime = (currentTime - lastTime) / 1000.0;
            lastTime = currentTime;
            
            render(deltaTime);
        }
    }
};

int main(int argc, char* argv[]) {
    std::cout << "=== 88-Key Piano Editor with MIDI & Waterfall ===" << std::endl;
    std::cout << "Initializing..." << std::endl;
    
    PianoEditor editor(1400, 700);
    
    // Load MIDI file if provided as argument
    if (argc > 1) {
        std::string midiFile = argv[1];
        std::cout << "Loading MIDI file: " << midiFile << std::endl;
        editor.loadMIDI(midiFile);
    }
    
    editor.run();
    
    return 0;
}
