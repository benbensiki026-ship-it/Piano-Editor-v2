#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>

// Simple MIDI file generator for demo purposes
class MIDIGenerator {
private:
    std::vector<uint8_t> data;
    
    void writeVarLen(uint32_t value) {
        uint32_t buffer = value & 0x7F;
        while ((value >>= 7)) {
            buffer <<= 8;
            buffer |= ((value & 0x7F) | 0x80);
        }
        while (true) {
            data.push_back(buffer & 0xFF);
            if (buffer & 0x80)
                buffer >>= 8;
            else
                break;
        }
    }
    
    void writeBytes(const std::vector<uint8_t>& bytes) {
        data.insert(data.end(), bytes.begin(), bytes.end());
    }
    
    void writeInt32(uint32_t value) {
        data.push_back((value >> 24) & 0xFF);
        data.push_back((value >> 16) & 0xFF);
        data.push_back((value >> 8) & 0xFF);
        data.push_back(value & 0xFF);
    }
    
    void writeInt16(uint16_t value) {
        data.push_back((value >> 8) & 0xFF);
        data.push_back(value & 0xFF);
    }
    
public:
    bool generateDemoMIDI(const std::string& filename) {
        data.clear();
        
        // MIDI Header Chunk
        writeBytes({'M', 'T', 'h', 'd'});
        writeInt32(6);  // Header length
        writeInt16(0);  // Format 0
        writeInt16(1);  // Number of tracks
        writeInt16(480); // Ticks per quarter note
        
        // Track Chunk
        std::vector<uint8_t> trackData;
        
        // Tempo: 500,000 microseconds per quarter note (120 BPM)
        trackData.insert(trackData.end(), {0, 0xFF, 0x51, 0x03, 0x07, 0xA1, 0x20});
        
        // Time signature: 4/4
        trackData.insert(trackData.end(), {0, 0xFF, 0x58, 0x04, 0x04, 0x02, 0x18, 0x08});
        
        // Generate C major scale (C4 to C5)
        int notes[] = {60, 62, 64, 65, 67, 69, 71, 72}; // C D E F G A B C
        int deltaTime = 240; // Half note
        
        for (int note : notes) {
            // Note On
            trackData.push_back(0); // Delta time
            writeVarLen(deltaTime);
            trackData.insert(trackData.end(), {0x90, static_cast<uint8_t>(note), 0x64}); // Channel 0, velocity 100
            
            // Note Off
            writeVarLen(deltaTime);
            trackData.insert(trackData.end(), {0x80, static_cast<uint8_t>(note), 0x40});
        }
        
        // Chord progression (C major, F major, G major, C major)
        struct Chord {
            std::vector<int> notes;
            int duration;
        };
        
        std::vector<Chord> chords = {
            {{60, 64, 67}, 480},  // C major (C, E, G)
            {{65, 69, 72}, 480},  // F major (F, A, C)
            {{67, 71, 74}, 480},  // G major (G, B, D)
            {{60, 64, 67}, 960}   // C major (longer)
        };
        
        for (const auto& chord : chords) {
            // Play all notes in chord simultaneously
            for (size_t i = 0; i < chord.notes.size(); i++) {
                int dt = (i == 0) ? 0 : 0; // All notes start at same time
                writeVarLen(dt);
                trackData.insert(trackData.end(), {0x90, static_cast<uint8_t>(chord.notes[i]), 0x64});
            }
            
            // Release all notes after duration
            writeVarLen(chord.duration);
            for (size_t i = 0; i < chord.notes.size(); i++) {
                int dt = (i == 0) ? 0 : 0;
                if (i > 0) writeVarLen(dt);
                trackData.insert(trackData.end(), {0x80, static_cast<uint8_t>(chord.notes[i]), 0x40});
            }
        }
        
        // End of track
        trackData.insert(trackData.end(), {0, 0xFF, 0x2F, 0x00});
        
        // Write track chunk
        writeBytes({'M', 'T', 'r', 'k'});
        writeInt32(trackData.size());
        writeBytes(trackData);
        
        // Write to file
        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "Could not create MIDI file: " << filename << std::endl;
            return false;
        }
        
        file.write(reinterpret_cast<const char*>(data.data()), data.size());
        file.close();
        
        std::cout << "Generated demo MIDI file: " << filename << std::endl;
        return true;
    }
};

int main(int argc, char* argv[]) {
    std::string filename = "demo.mid";
    
    if (argc > 1) {
        filename = argv[1];
    }
    
    MIDIGenerator generator;
    if (generator.generateDemoMIDI(filename)) {
        std::cout << "Successfully created " << filename << std::endl;
        return 0;
    } else {
        std::cerr << "Failed to create MIDI file" << std::endl;
        return 1;
    }
}
