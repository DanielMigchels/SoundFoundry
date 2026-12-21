#pragma once

#include <array>

namespace soundfoundry {

// Source IDs and style slots are saved in projects. Append, don't reorder.
enum Source : unsigned {
    Master, DrumBus, Kick, Snare, HiHat, Toms, Overheads, Guitar, GuitarBus, Bass, Vocals,
    LeadVocals, BackingVocals, VocalDoubles, Harmonies, Choir, RapVocals, HarshVocals, SpokenWord, VocalBus,
    Keys, Piano, ElectricPiano, Organ, Clavinet, SynthLead, SynthPad, SynthBass, Arpeggio, KeysBus,
    DrumRoom, Percussion, DrumLoop, ElectronicDrums,
    AcousticGuitar, CleanElectric, RhythmGuitar, LeadGuitar, BassDI, UprightBass, Bass808,
    InstrumentBus, Strings, Violin, Cello, Brass, Saxophone, Woodwinds, Orchestra, Ambience,
    SourceCount
};

inline constexpr unsigned StyleCount = 12;
enum Family : unsigned { Voices, Keyboards, Drums, Guitars, Ensemble, FamilyCount };

struct SourceProfile {
    const char* name;
    Family family;
    float highPassHz; // Zero leaves the filter off.
    float lowDb, highDb, thresholdDb, ratio;
    float width = 100;
};

inline constexpr std::array<SourceProfile, SourceCount> sources{{
    // Source                   Family     HP    Low   High  Comp   Ratio  Width
    {"Master bus",             Ensemble,    0,    0,    0,   -18,   2},
    {"Drum bus / complete kit",Drums,       0,    0,    0,   -18,   2},
    {"Kick",                   Drums,      30,    0,    0,   -18,   3},
    {"Snare",                  Drums,      75,    0,    0,   -18,   3},
    {"Hi-hat",                 Drums,      75,    0,    0,   -18,   3},
    {"Toms",                   Drums,      75,    0,    0,   -18,   3},
    {"Overheads",              Drums,       0,    0,    0,   -18,   3,   108},
    {"Guitar",                 Guitars,    75,    0,    0,   -18,   3},
    {"Guitar bus",             Guitars,    75,    0,    0,   -18,   3},
    {"Bass guitar",            Guitars,    30,    0,    0,   -18,   3},
    {"Vocals",                 Voices,     75,    0,    0,   -22,   3},
    {"Lead vocals",            Voices,     80,   -0.5f, 1,   -20,   2.5f},
    {"Backing vocals",         Voices,    150,   -1.5f,-1,   -22,   3,   115},
    {"Vocal doubles",          Voices,    120,   -1,   -0.5f,-21,   3,   110},
    {"Harmonies",              Voices,    135,   -1,    0.5f,-20,   2,   118},
    {"Choir",                  Voices,     70,    0.5f, 0.5f,-16,   1.5f,110},
    {"Rap vocals",             Voices,     85,    0.5f, 1,   -21,   3.5f},
    {"Harsh vocals",           Voices,     95,    1,   -1.5f,-19,   4},
    {"Spoken word",            Voices,     70,    0.5f, 0,   -20,   2},
    {"Vocal bus",              Voices,     65,   -0.5f, 0.5f,-15,   1.5f,104},
    {"Keys",                   Keyboards,  65,   -0.5f, 0.5f,-16,   1.8f,105},
    {"Piano",                  Keyboards,  35,    0.5f, 0.5f,-15,   1.5f,108},
    {"Electric piano",         Keyboards,  55,    1,   -0.5f,-17,   2,   104},
    {"Organ",                  Keyboards,  45,    0.5f,-1,   -14,   1.5f,112},
    {"Clavinet",               Keyboards,  85,   -0.5f, 1,   -18,   2.5f},
    {"Synth lead",             Keyboards,  90,   -1,    0.5f,-15,   2},
    {"Synth pad",              Keyboards, 130,   -1,   -1,   -13,   1.3f,120},
    {"Synth bass",             Keyboards,  25,    1,   -1,   -17,   2.5f, 80},
    {"Arpeggio",               Keyboards, 115,   -1,    1,   -18,   2,   110},
    {"Keys bus",               Keyboards,  40,   -0.5f, 0,   -13,   1.4f,106},
    {"Drum room",              Drums,      55,    1,   -1,   -21,   4,   115},
    {"Percussion",             Drums,     100,   -0.5f, 1,   -17,   2},
    {"Drum loop",              Drums,      35,    0.5f, 0.5f,-16,   2,   103},
    {"Electronic drums",       Drums,      24,    1,    0.5f,-14,   2.5f},
    {"Acoustic guitar",        Guitars,    85,   -0.5f, 1,   -18,   2},
    {"Clean electric",         Guitars,    90,    0.5f, 0.5f,-17,   2.5f},
    {"Rhythm guitar",          Guitars,    95,   -0.5f,-0.5f,-14,   1.8f,106},
    {"Lead guitar",            Guitars,   105,    0.5f, 1,   -18,   2.5f},
    {"Bass DI",                Guitars,    28,    1,   -0.5f,-20,   3.5f},
    {"Upright bass",           Guitars,    35,    0.5f,-1,   -17,   2},
    {"808 bass",               Guitars,    20,    1,   -2,   -15,   2,    60},
    {"Instrument bus",         Ensemble,   30,   -0.5f, 0,   -14,   1.5f,103},
    {"Strings",                Ensemble,   55,    0.5f,-0.5f,-14,   1.4f,112},
    {"Violin",                 Ensemble,  140,    0.5f,-1.5f,-16,   1.7f},
    {"Cello",                  Ensemble,   45,    1,    0,   -16,   1.8f},
    {"Brass",                  Ensemble,   70,    0.5f,-1,   -17,   2.5f,104},
    {"Saxophone",              Ensemble,   90,    1,   -0.5f,-18,   2},
    {"Woodwinds",              Ensemble,  110,    0,    0.5f,-16,   1.5f},
    {"Orchestra",              Ensemble,   25,    0,    0,   -12,   1.2f,108},
    {"FX / ambience",          Ensemble,   50,   -1,    0,   -12,   1.3f,125}
}};

} // namespace soundfoundry
