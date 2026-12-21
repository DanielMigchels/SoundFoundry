#pragma once

#include "Processor.h"

namespace soundfoundry {
namespace styles {

struct Setting {
    ParameterId id = ParameterCount;
    float value = 0;
};

// EQ and threshold are offsets from the source profile. Named controls are absolute.
struct Style {
    const char* name;
    float low = 0, high = 0, threshold = 0;
    Setting controls[6]{};
};

inline constexpr Style
    natural{"Natural", 0, 0, 2, {{Glue, .25f}}},
    intimate{"Intimate", 1, -1.5f, 1, {{ReverbEnabled, 1}, {ReverbTime, .55f}, {ReverbMix, 7}}},
    velvet{"Velvet", 1, -2, -1, {{SaturationEnabled, 1}, {SaturationDrive, 4}}},
    warm{"Warm", 1.5f, -.75f, 0, {{Body, .55f}}},
    clear{"Clear", -1, 1.5f, 1, {{Clarity, .56f}}},
    balanced{"Balanced", 0, 0, 0, {{Glue, .4f}}},
    bright{"Bright", -.5f, 2, 0, {{Clarity, .58f}}},
    tight{"Tight", -1, .5f, -2, {{Control, .62f}, {Punch, .58f}}},
    punch{"Punchy", 1, 1, -1, {{Punch, .68f}, {Glue, .55f}}},
    forward{"Up front", -.5f, 1.5f, -2, {{Control, .6f}, {CompressorRatio, 3}}},
    polished{"Pop polish", -.5f, 1, -1, {{Glue, .58f}, {SaturationEnabled, 1}, {SaturationDrive, 3}}},
    soul{"Vintage soul", 1.5f, -1, -1, {{SaturationEnabled, 1}, {SaturationDrive, 7}, {Control, .55f}}},
    tape{"Warm tape", 1, -1.5f, 0, {{SaturationEnabled, 1}, {SaturationDrive, 8}, {LowPassEnabled, 1}, {LowPassFrequency, 14000}}},
    loFi{"Lo-fi", 1, -2, -2, {{LowPassEnabled, 1}, {LowPassFrequency, 4800}, {SaturationEnabled, 1}, {SaturationDrive, 10}}},
    grit{"Grit", -.5f, 1, 0, {{SaturationEnabled, 1}, {SaturationDrive, 12}, {Punch, .6f}}},
    crunch{"Crunch", 1, 1, 1, {{DistortionEnabled, 1}, {DistortionDrive, 15}, {DistortionOutput, -2}}},
    fuzz{"Fuzz", 2, -.5f, 2, {{DistortionEnabled, 1}, {DistortionDrive, 23}, {DistortionOutput, -1}, {LowPassEnabled, 1}, {LowPassFrequency, 7800}}},
    dark{"Dark", 1.5f, -2.5f, 1, {{LowPassEnabled, 1}, {LowPassFrequency, 10500}}},
    wide{"Wide stereo", -.5f, .75f, 1, {{WidthEnabled, 1}, {Width, 130}}},
    glue{"Bus glue", .5f, 0, -2, {{Glue, .7f}, {CompressorRatio, 1.5f}}},
    softGlue{"Gentle glue", 0, -.5f, 2, {{Glue, .28f}, {CompressorRatio, 1.2f}}},
    open{"Open dynamics", -.5f, .5f, 0, {{CompressorEnabled, 0}}},
    modern{"Modern edge", -.5f, 1.5f, -1, {{SaturationEnabled, 1}, {SaturationDrive, 6}, {Punch, .6f}}},
    heavy{"Heavy weight", 2, -.5f, -1, {{SaturationEnabled, 1}, {SaturationDrive, 9}, {Glue, .65f}}},
    indie{"Indie rock", 0, 1, -1, {{SaturationEnabled, 1}, {SaturationDrive, 5}, {ReverbEnabled, 1}, {ReverbMix, 8}}},
    disco{"Disco", .5f, 1.5f, -2, {{Punch, .62f}, {WidthEnabled, 1}, {Width, 110}}},
    club{"Club", 1.5f, 1, -2, {{Glue, .65f}, {Punch, .62f}, {SaturationEnabled, 1}, {SaturationDrive, 4}}},
    jazz{"Small jazz club", .5f, -.5f, 2, {{ReverbEnabled, 1}, {ReverbTime, .9f}, {ReverbMix, 11}, {Glue, .3f}}},
    chamber{"Chamber", .5f, 0, 1, {{ReverbEnabled, 1}, {ReverbTime, 1.35f}, {ReverbMix, 16}}},
    room{"Live room", 0, .5f, 0, {{ReverbEnabled, 1}, {ReverbTime, .7f}, {ReverbMix, 14}}},
    plate{"Bright plate", -.5f, 2, -1, {{ReverbEnabled, 1}, {ReverbTime, 1.7f}, {ReverbMix, 19}}},
    hall{"Concert hall", 0, .5f, 2, {{ReverbEnabled, 1}, {ReverbTime, 2.45f}, {ReverbMix, 23}}},
    cathedral{"Cathedral", .5f, -1, 1, {{ReverbEnabled, 1}, {ReverbTime, 3.8f}, {ReverbMix, 32}}},
    cinema{"Cinematic", 1, .5f, 2, {{ReverbEnabled, 1}, {ReverbTime, 2.8f}, {ReverbMix, 20}, {WidthEnabled, 1}, {Width, 122}}},
    cloud{"Floating", -1, -1, 1, {{ReverbEnabled, 1}, {ReverbTime, 3.2f}, {ReverbMix, 34}, {WidthEnabled, 1}, {Width, 137}}},
    slap{"Slapback", 0, 1, -1, {{DelayEnabled, 1}, {DelayTime, 102}, {DelayMix, 15}}},
    dub{"Dub echo", 1.5f, -2, 1, {{DelayEnabled, 1}, {DelayTime, 415}, {DelayMix, 32}, {SaturationEnabled, 1}, {SaturationDrive, 7}}},
    dream{"Dream pop", -.5f, 1, 0, {{DelayEnabled, 1}, {DelayTime, 325}, {DelayMix, 16}, {ReverbEnabled, 1}, {ReverbTime, 2.6f}, {ReverbMix, 24}}},
    orbit{"Deep space", 0, -1, 1, {{DelayEnabled, 1}, {DelayTime, 575}, {DelayMix, 28}, {ReverbEnabled, 1}, {ReverbTime, 3.65f}, {ReverbMix, 30}}},
    rhythm{"Rhythmic echo", -.5f, .5f, -1, {{DelayEnabled, 1}, {DelayTime, 188}, {DelayMix, 21}, {Punch, .6f}}};

inline constexpr Style
    close{"Close mic", .5f, -.5f, -2, {{DeEsserEnabled, 1}, {DeEsserAmount, 35}, {Control, .56f}}},
    airy{"Breathy air", -.5f, 2, 1, {{DeEsserEnabled, 1}, {DeEsserFrequency, 7200}, {ReverbEnabled, 1}, {ReverbMix, 9}}},
    silk{"Silky R&B", 1, .5f, -2, {{DeEsserEnabled, 1}, {ReverbEnabled, 1}, {ReverbTime, 1.35f}, {ReverbMix, 13}}},
    ballad{"Power ballad", .5f, 1, -2, {{ReverbEnabled, 1}, {ReverbTime, 2.1f}, {ReverbMix, 17}, {DelayEnabled, 1}, {DelayTime, 350}, {DelayMix, 9}}},
    rockLead{"Rock lead", .5f, 1.5f, -1, {{SaturationEnabled, 1}, {SaturationDrive, 9}, {DeEsserEnabled, 1}, {DelayEnabled, 1}, {DelayTime, 135}, {DelayMix, 9}}},
    rap{"Tight rap", 0, 1, -3, {{DeEsserEnabled, 1}, {DeEsserAmount, 55}, {CompressorRatio, 4}, {Control, .61f}}},
    adLib{"Ad-libs", -2, 1, 0, {{DelayEnabled, 1}, {DelayTime, 255}, {DelayMix, 25}, {LowPassEnabled, 1}, {LowPassFrequency, 9500}}},
    radio{"Radio voice", 1.5f, 1, -3, {{DeEsserEnabled, 1}, {CompressorRatio, 3.5f}, {SaturationEnabled, 1}, {SaturationDrive, 5}}},
    narration{"Narration", 0, -.5f, -1, {{DeEsserEnabled, 1}, {DeEsserAmount, 40}, {CompressorRatio, 2}}},
    telephone{"Telephone", -2, -1, -1, {{HighPassFrequency, 420}, {LowPassEnabled, 1}, {LowPassFrequency, 3400}, {SaturationEnabled, 1}, {SaturationDrive, 8}}},
    scream{"Metal scream", .5f, .5f, -2, {{DeEsserEnabled, 1}, {DeEsserAmount, 65}, {SaturationEnabled, 1}, {SaturationDrive, 12}, {CompressorRatio, 4}}},
    growl{"Low growl", 2, -1, -1, {{SaturationEnabled, 1}, {SaturationDrive, 10}, {HighPassFrequency, 65}, {Body, .6f}}},
    rasp{"Raspy edge", 0, 1.5f, 1, {{DeEsserEnabled, 1}, {DistortionEnabled, 1}, {DistortionDrive, 16}, {DistortionOutput, -2}}},
    tame{"Tame the bite", .5f, -2, -1, {{DeEsserEnabled, 1}, {DeEsserAmount, 72}, {DeEsserFrequency, 4600}}},
    blend{"Tucked behind", -1, -1.5f, -2, {{ReverbEnabled, 1}, {ReverbTime, 1.25f}, {ReverbMix, 18}, {OutputGain, -2}}},
    stack{"Wide stack", -1, .5f, -2, {{WidthEnabled, 1}, {Width, 132}, {ReverbEnabled, 1}, {ReverbTime, 1.6f}, {ReverbMix, 14}}},
    doubleTrack{"Short double", -.5f, -.5f, -1, {{DelayEnabled, 1}, {DelayTime, 28}, {DelayMix, 20}}},
    gang{"Gang vocals", .5f, 1, -2, {{SaturationEnabled, 1}, {SaturationDrive, 8}, {ReverbEnabled, 1}, {ReverbTime, .65f}, {ReverbMix, 15}}},
    gospel{"Gospel", 1, 1, -1, {{ReverbEnabled, 1}, {ReverbTime, 1.9f}, {ReverbMix, 17}, {Glue, .6f}}},
    hymn{"Choral bloom", .5f, 1.5f, 2, {{ReverbEnabled, 1}, {ReverbTime, 3}, {ReverbMix, 26}, {WidthEnabled, 1}, {Width, 116}}};

inline constexpr Style
    felt{"Felt piano", 1, -2.5f, 2, {{LowPassEnabled, 1}, {LowPassFrequency, 8500}, {ReverbEnabled, 1}, {ReverbMix, 8}}},
    grand{"Concert grand", .5f, 1, 3, {{ReverbEnabled, 1}, {ReverbTime, 2}, {ReverbMix, 15}, {Glue, .2f}}},
    upright{"Close upright", 1, -.5f, 1, {{WidthEnabled, 1}, {Width, 87}, {SaturationEnabled, 1}, {SaturationDrive, 3}}},
    popKeys{"Pop keys", -1, 1.5f, -2, {{Punch, .58f}, {ReverbEnabled, 1}, {ReverbMix, 8}}},
    tines{"Glass tines", -.5f, 2.5f, 1, {{DelayEnabled, 1}, {DelayTime, 235}, {DelayMix, 12}}},
    neoSoul{"Neo soul", 1, -1, -1, {{SaturationEnabled, 1}, {SaturationDrive, 6}, {ReverbEnabled, 1}, {ReverbTime, 1.4f}, {ReverbMix, 12}}},
    funk{"Dry funk", -1, 1, -2, {{Punch, .65f}, {Control, .56f}}},
    drawbar{"Warm drawbars", 1, -.5f, 1, {{SaturationEnabled, 1}, {SaturationDrive, 6}}},
    rockOrgan{"Driven rock organ", 0, 2, 0, {{SaturationEnabled, 1}, {SaturationDrive, 14}, {LowPassEnabled, 1}, {LowPassFrequency, 11500}}},
    pipes{"Pipe organ hall", 1.5f, .5f, 3, {{HighPassFrequency, 22}, {ReverbEnabled, 1}, {ReverbTime, 3.4f}, {ReverbMix, 24}}},
    garage{"Garage bite", -.5f, 2, -1, {{DistortionEnabled, 1}, {DistortionDrive, 13}, {DistortionOutput, -2}, {WidthEnabled, 1}, {Width, 85}}},
    analog{"Analog warmth", .5f, -1, 0, {{SaturationEnabled, 1}, {SaturationDrive, 7}, {LowPassEnabled, 1}, {LowPassFrequency, 12500}}},
    pluck{"Plucked", -1, 1.5f, -1, {{Punch, .7f}, {DelayEnabled, 1}, {DelayTime, 155}, {DelayMix, 13}}},
    shimmer{"Shimmering air", -1, 2, 2, {{ReverbEnabled, 1}, {ReverbTime, 2.3f}, {ReverbMix, 25}, {WidthEnabled, 1}, {Width, 128}}},
    neon{"Synthwave", .5f, 1, -1, {{SaturationEnabled, 1}, {SaturationDrive, 5}, {DelayEnabled, 1}, {DelayTime, 375}, {DelayMix, 18}}},
    pulse{"Sequenced pulse", -1, .5f, -2, {{Punch, .63f}, {GateEnabled, 1}, {GateThreshold, -42}, {GateRelease, 85}}},
    bed{"Under the vocal", -.5f, -2, -1, {{WidthEnabled, 1}, {Width, 118}, {OutputGain, -2}}},
    lead{"Singing lead", .5f, 1.5f, -1, {{DelayEnabled, 1}, {DelayTime, 295}, {DelayMix, 14}, {ReverbEnabled, 1}, {ReverbMix, 10}}},
    solo{"Solo spotlight", -.5f, 1.5f, 0, {{ReverbEnabled, 1}, {ReverbTime, 1.2f}, {ReverbMix, 12}, {Control, .57f}}},
    sustain{"Long sustain", .5f, .5f, -3, {{Glue, .65f}, {SaturationEnabled, 1}, {SaturationDrive, 7}}},
    finger{"Fingerstyle", .5f, 1.5f, 2, {{Punch, .42f}, {ReverbEnabled, 1}, {ReverbMix, 10}}},
    strum{"Bright strum", -1, 2, -2, {{Control, .58f}, {HighPassFrequency, 105}}},
    clean{"Clean chime", -.5f, 2, 1, {{ReverbEnabled, 1}, {ReverbTime, 1.1f}, {ReverbMix, 11}}},
    country{"Country twang", -.5f, 2.5f, -1, {{DelayEnabled, 1}, {DelayTime, 85}, {DelayMix, 12}}},
    blues{"Blues crunch", 1, .5f, -1, {{SaturationEnabled, 1}, {SaturationDrive, 11}, {ReverbEnabled, 1}, {ReverbMix, 9}}},
    metal{"Tight metal", .5f, 1, 2, {{HighPassFrequency, 85}, {LowPassEnabled, 1}, {LowPassFrequency, 11500}, {GateEnabled, 1}, {GateRelease, 105}}},
    wall{"Wall of guitars", 1, -.5f, -1, {{WidthEnabled, 1}, {Width, 118}, {Glue, .62f}, {SaturationEnabled, 1}, {SaturationDrive, 6}}},
    shoegaze{"Shoegaze", .5f, -1, 0, {{DistortionEnabled, 1}, {DistortionDrive, 14}, {DistortionOutput, -2}, {ReverbEnabled, 1}, {ReverbTime, 3}, {ReverbMix, 29}}};

inline constexpr Style
    sub{"Deep sub", 2, -2, 1, {{HighPassFrequency, 22}, {LowPassEnabled, 1}, {LowPassFrequency, 2500}, {WidthEnabled, 1}, {Width, 25}}},
    focused{"Focused low end", 1, 0, -1, {{WidthEnabled, 1}, {Width, 50}, {Control, .58f}}},
    pick{"Pick attack", -.5f, 2.5f, -1, {{Punch, .64f}, {SaturationEnabled, 1}, {SaturationDrive, 8}}},
    slapBass{"Slap bass", 1.5f, 2, -2, {{CompressorRatio, 4}, {Control, .62f}}},
    fingerBass{"Finger bass", 1, .5f, -1, {{Glue, .58f}, {SaturationEnabled, 1}, {SaturationDrive, 4}}},
    dubBass{"Dub bass", 2, -3, -1, {{LowPassEnabled, 1}, {LowPassFrequency, 3200}, {SaturationEnabled, 1}, {SaturationDrive, 6}}},
    bowed{"Bowed", .5f, -1, 2, {{ReverbEnabled, 1}, {ReverbTime, 1.65f}, {ReverbMix, 12}}},
    pizz{"Pizzicato", .5f, 2, -1, {{Punch, .6f}, {ReverbEnabled, 1}, {ReverbTime, .6f}, {ReverbMix, 9}}},
    boom{"Big bottom", 2.5f, -.5f, -1, {{Body, .62f}, {SaturationEnabled, 1}, {SaturationDrive, 5}}},
    click{"Beater click", -.5f, 3, -1, {{Punch, .66f}, {GateRelease, 110}}},
    shortHit{"Short and tight", -.5f, 1, -2, {{GateEnabled, 1}, {GateThreshold, -40}, {GateAttack, 1}, {GateRelease, 70}}},
    weight{"Big shell", 2, 1, 0, {{GateRelease, 290}, {Punch, .58f}}},
    crack{"Sharp crack", -1, 2.5f, -1, {{Punch, .64f}, {SaturationEnabled, 1}, {SaturationDrive, 5}}},
    brush{"Jazz brushes", .5f, -1, 2, {{GateEnabled, 0}, {CompressorRatio, 1.5f}, {ReverbEnabled, 1}, {ReverbMix, 9}}},
    arena{"Arena rock", 1.5f, 1, -2, {{ReverbEnabled, 1}, {ReverbTime, 1.65f}, {ReverbMix, 20}, {Punch, .6f}}},
    gated{"Gated attack", .5f, 1.5f, -2, {{GateEnabled, 1}, {GateThreshold, -34}, {GateAttack, 1}, {GateRelease, 145}}},
    crush{"Room crush", 1, .5f, -5, {{CompressorEnabled, 1}, {CompressorRatio, 6}, {SaturationEnabled, 1}, {SaturationDrive, 11}}},
    air{"Cymbal air", -1, 2.5f, 0, {{HighPassEnabled, 1}, {HighPassFrequency, 300}}},
    mellow{"Soft cymbals", -.5f, -2, 0, {{LowPassEnabled, 1}, {LowPassFrequency, 11500}}},
    shimmerKit{"Stereo sparkle", -.5f, 1.5f, 0, {{WidthEnabled, 1}, {Width, 120}}},
    thin{"Top only", -2, .5f, 0, {{HighPassEnabled, 1}, {HighPassFrequency, 550}}},
    breakbeat{"Breakbeat", 1, 1, -2, {{SaturationEnabled, 1}, {SaturationDrive, 9}, {Punch, .65f}}},
    trap{"Trap", 2, 1.5f, -1, {{Control, .6f}, {SaturationEnabled, 1}, {SaturationDrive, 6}}},
    boomBap{"Boom bap", 2, -1, -2, {{SaturationEnabled, 1}, {SaturationDrive, 10}, {LowPassEnabled, 1}, {LowPassFrequency, 12000}}},
    latin{"Latin percussion", -.5f, 1.5f, -1, {{Punch, .58f}, {ReverbEnabled, 1}, {ReverbMix, 11}}},
    lush{"Lush strings", 1, -.5f, 1, {{ReverbEnabled, 1}, {ReverbTime, 2.2f}, {ReverbMix, 20}, {WidthEnabled, 1}, {Width, 118}}},
    fanfare{"Fanfare", .5f, 1.5f, -1, {{Punch, .64f}, {ReverbEnabled, 1}, {ReverbTime, 1.35f}, {ReverbMix, 15}}},
    bigBand{"Big band", .5f, 1, -2, {{Glue, .6f}, {SaturationEnabled, 1}, {SaturationDrive, 5}}},
    breath{"Breath detail", -.5f, 2, 2, {{Glue, .25f}, {ReverbEnabled, 1}, {ReverbMix, 11}}},
    score{"Film score", .5f, .5f, 3, {{ReverbEnabled, 1}, {ReverbTime, 2.65f}, {ReverbMix, 15}, {Glue, .2f}}},
    distant{"Distant", -1, -2.5f, 1, {{ReverbEnabled, 1}, {ReverbTime, 3.25f}, {ReverbMix, 39}, {OutputGain, -3}}};

using Bank = std::array<Style, StyleCount>;
inline constexpr Bank guitar{{
    {"Distorted metal", 0, 0, 0, {{DistortionEnabled, 1}}},
    {"Classic blues", 1.5f, 1, 0, {{DistortionEnabled, 1}, {Body, .58f}, {Punch, .62f}}},
    {"Acoustic", 0, 1.5f, 0, {{Clarity, .62f}, {Control, .58f}, {ReverbEnabled, 1}, {ReverbMix, 12}}},
    clean, country, crunch, metal, wall, lead, fuzz, dream, shoegaze
}};

inline constexpr auto banks = [] {
    std::array<Bank, SourceCount> bank{};
    bank[Vocals] = {{
        {"Soft"}, {"Aggressive", 1.5f, 1, 0, {{Body, .58f}, {Punch, .62f}, {SaturationEnabled, 1}}},
        {"Warm", 0, 1.5f, 0, {{Clarity, .62f}, {Control, .58f}}},
        {"Bright", 0, 0, 0, {{Body, .58f}, {Clarity, .55f}, {ReverbEnabled, 1}, {ReverbTime, 1.8f}, {ReverbMix, 18}}},
        close, airy, silk, rockLead, scream, rap, ballad, dream
    }};
    bank[LeadVocals] = {forward, close, intimate, airy, polished, silk, ballad, rockLead, rap, scream, slap, dream};
    bank[BackingVocals] = {blend, stack, silk, airy, velvet, doubleTrack, plate, dream, gang, gospel, hymn, distant};
    bank[VocalDoubles] = {doubleTrack, blend, tight, bright, stack, rockLead, slap, gang, telephone, adLib, dream, wide};
    bank[Harmonies] = {stack, blend, airy, intimate, silk, ballad, gospel, chamber, cloud, hymn, wide, distant};
    bank[Choir] = {chamber, natural, warm, open, gospel, hymn, hall, cathedral, cinema, cloud, gang, distant};
    bank[RapVocals] = {rap, forward, close, warm, radio, grit, trap, slap, adLib, dub, telephone, rasp};
    bank[HarshVocals] = {scream, growl, rasp, tame, rockLead, gang, grit, crunch, tight, slap, arena, telephone};
    bank[SpokenWord] = {narration, close, radio, intimate, natural, clear, warm, tame, velvet, forward, telephone, room};
    bank[VocalBus] = {glue, softGlue, polished, warm, clear, stack, wide, silk, gospel, indie, tape, hall};

    bank[Keys] = {balanced, intimate, popKeys, warm, bright, jazz, neoSoul, funk, tape, loFi, dream, cinema};
    bank[Piano] = {grand, felt, upright, intimate, popKeys, jazz, natural, bright, ballad, chamber, hall, cinema};
    bank[ElectricPiano] = {neoSoul, tines, velvet, funk, jazz, analog, popKeys, grit, tape, loFi, dream, orbit};
    bank[Organ] = {drawbar, gospel, rockOrgan, pipes, jazz, soul, garage, dub, plate, cathedral, wide, dark};
    bank[Clavinet] = {funk, tight, bright, soul, neoSoul, grit, garage, crunch, slap, dub, rhythm, loFi};
    bank[SynthLead] = {lead, modern, analog, neon, pluck, bright, forward, grit, fuzz, dream, rhythm, orbit};
    bank[SynthPad] = {bed, cloud, warm, analog, wide, shimmer, neon, dark, dream, cinema, orbit, distant};
    bank[SynthBass] = {focused, sub, analog, tight, punch, heavy, trap, club, dubBass, grit, crunch, fuzz};
    bank[Arpeggio] = {pulse, pluck, tines, neon, analog, funk, rhythm, dream, shimmer, dub, loFi, orbit};
    bank[KeysBus] = {softGlue, balanced, popKeys, warm, clear, wide, glue, bed, tape, jazz, cinema, cloud};

    bank[DrumBus] = {{
        {"Modern metal"}, {"Classic rock", 1.5f, 1, 0, {{Body, .58f}, {Punch, .62f}}},
        {"Intimate", 0, 1.5f, 0, {{Clarity, .62f}, {Control, .58f}}},
        punch, glue, breakbeat, arena, crush, boomBap, jazz, club, tape
    }};
    bank[Kick] = {Style{"Kick"}, boom, click, shortHit, punch, focused, sub, gated, breakbeat, tape, trap, grit};
    bank[Snare] = {Style{"Snare"}, crack, weight, shortHit, brush, punch, gated, arena, plate, tape, boomBap, grit};
    bank[HiHat] = {Style{"Hi-hat"}, air, mellow, thin, shimmerKit, clear, loFi, velvet, room, tape, rhythm, dark};
    bank[Toms] = {Style{"Toms"}, weight, gated, shortHit, punch, boom, arena, room, tape, crush, cinema, crack};
    bank[Overheads] = {Style{"Overheads"}, shimmerKit, air, thin, mellow, room, wide, tape, crush, clear, dark, chamber};
    bank[DrumRoom] = {room, crush, arena, gated, punch, dark, wide, tape, heavy, breakbeat, chamber, cinema};
    bank[Percussion] = {latin, natural, tight, punch, air, room, jazz, brush, rhythm, dub, loFi, cinema};
    bank[DrumLoop] = {breakbeat, boomBap, trap, disco, club, punch, tight, tape, loFi, crush, grit, dub};
    bank[ElectronicDrums] = {club, trap, boomBap, disco, modern, focused, punch, shortHit, crush, analog, loFi, rhythm};

    bank[Guitar] = bank[GuitarBus] = guitar;
    bank[Bass] = {{
        {"Modern / heavy"}, {"Round", 1.5f, 1, 0, {{Body, .58f}, {Punch, .62f}}},
        {"Natural", 0, 1.5f, 0, {{Clarity, .62f}, {Control, .58f}}},
        fingerBass, slapBass, pick, focused, sub, dubBass, grit, fuzz, tape
    }};
    bank[AcousticGuitar] = {finger, strum, natural, intimate, clear, warm, country, indie, room, chamber, wide, dream};
    bank[CleanElectric] = {clean, funk, country, jazz, soul, neoSoul, blues, slap, plate, rhythm, dream, orbit};
    bank[RhythmGuitar] = {tight, metal, wall, indie, crunch, garage, funk, blues, heavy, grit, fuzz, shoegaze};
    bank[LeadGuitar] = {lead, solo, sustain, blues, country, clean, modern, grit, slap, arena, dream, shoegaze};
    bank[BassDI] = {fingerBass, pick, slapBass, focused, natural, soul, tight, heavy, boom, grit, crunch, fuzz};
    bank[UprightBass] = {natural, jazz, pizz, bowed, fingerBass, warm, focused, intimate, tape, room, chamber, cinema};
    bank[Bass808] = {sub, trap, focused, punch, boom, shortHit, heavy, dubBass, club, grit, crunch, fuzz};

    bank[Master] = {{
        {"Transparent", 0, 0, 0, {{Glue, .35f}}},
        {"Rock", 1.5f, 1, 0, {{Body, .58f}, {Punch, .62f}, {Glue, .6f}}},
        {"Heavy", 0, 1.5f, 0, {{Clarity, .62f}, {Control, .58f}, {Glue, .6f}}},
        {"Intimate", 0, 0, 0, {{Body, .58f}, {Clarity, .55f}, {Glue, .6f}, {ReverbEnabled, 1}, {ReverbTime, 1.8f}, {ReverbMix, 18}}},
        balanced, softGlue, polished, warm, open, club, tape, glue
    }};
    bank[InstrumentBus] = {balanced, softGlue, glue, open, warm, clear, tape, wide, bed, polished, indie, score};
    bank[Strings] = {lush, natural, bowed, pizz, intimate, chamber, hall, wide, shimmer, score, cinema, distant};
    bank[Violin] = {solo, natural, bowed, pizz, intimate, velvet, warm, chamber, hall, lush, score, distant};
    bank[Cello] = {bowed, natural, pizz, warm, intimate, solo, velvet, chamber, hall, dark, score, cinema};
    bank[Brass] = {bigBand, fanfare, jazz, punch, velvet, soul, room, chamber, hall, score, cinema, grit};
    bank[Saxophone] = {jazz, solo, breath, intimate, soul, velvet, bigBand, grit, slap, plate, chamber, hall};
    bank[Woodwinds] = {breath, natural, solo, intimate, warm, clear, chamber, room, hall, score, cinema, distant};
    bank[Orchestra] = {score, open, natural, softGlue, chamber, hall, cathedral, cinema, wide, fanfare, lush, distant};
    bank[Ambience] = {wide, room, dark, cloud, shimmer, distant, cinema, loFi, dub, rhythm, dream, orbit};
    return bank;
}();
} // namespace styles

inline Values makePreset(unsigned source, unsigned style) {
    if (source >= SourceCount) source = Master;
    style %= StyleCount;
    const auto& profile = sources[source];
    const auto& sound = styles::banks[source][style];
    Values v = defaults();
    v[SourceSelector] = static_cast<float>(source);
    v[StyleSelector] = static_cast<float>(style);
    v[HighPassEnabled] = profile.highPassHz > 0;
    v[HighPassFrequency] = profile.highPassHz > 0 ? profile.highPassHz : 75;
    v[LowPassEnabled] = source == HiHat;
    v[LowPassFrequency] = 17000;
    v[LowTone] = profile.lowDb + sound.low;
    v[HighTone] = profile.highDb + sound.high;
    v[GateEnabled] = source == Kick || source == Snare || source == Toms;
    v[GateThreshold] = -48;
    v[GateAttack] = 3;
    v[GateRelease] = 170;
    v[CompressorEnabled] = source != HiHat && source != Overheads;
    v[CompressorThreshold] = profile.thresholdDb + sound.threshold;
    v[CompressorRatio] = profile.ratio;
    v[SaturationDrive] = profile.family == Voices ? 4 : 6;
    v[SaturationOutput] = -1;
    v[DistortionDrive] = 8;
    v[DistortionOutput] = -8;
    v[DelayTime] = 280;
    v[DelayMix] = 18;
    v[ReverbTime] = .8f;
    v[ReverbMix] = 10;
    v[WidthEnabled] = profile.width != 100 || source == DrumBus || source == Master;
    v[Width] = profile.width;
    v[LimiterEnabled] = source == Master;
    v[DeEsserEnabled] = profile.family == Voices && source != Vocals && source != Choir;
    for (const auto& setting : sound.controls) {
        if (setting.id == ParameterCount) break;
        v[setting.id] = setting.value;
    }
    return v;
}

} // namespace soundfoundry
