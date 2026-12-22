/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "PEAK REDUCTION", u8"The one knob: more of it, calmer sound." },
    { "GAIN", u8"Extra level after the automatic match." },
    { "TUBE", u8"The tube behind the compressor: warmth, then dirt." },
    { "EMPHASIS", u8"Makes it listen to the highs: tames a sharp voice." },
    { "MIX", u8"Less than 100 %: the untouched signal beside it." },
    { "MODE", u8"COMP: gentle. LIMIT: firmer." },
    { "MEMORY", u8"How long the light cell remembers. More: slower, smoother." },
    { "LOW CUT", u8"The detector hears no bass below this." },
    { "DISPLAY", u8"The lamp mirrored in the train window is the gain reduction." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"A slow opto compressor with a tube behind it. It never hurries, and that is the point.", u8"" },
    { 'H', u8"Good night in 10 seconds", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a voice, a bass or a pad (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"Turn PEAK REDUCTION until the needle rests around 3 to 5." },
    { 'R', u8"STEP 3", u8"A little TUBE for warmth. Done." },
    { 'H', u8"How it works", u8"" },
    { 'P', u8"A lamp shines on a light cell. The cell reacts in about 10 ms, forgets half of it quickly and the rest slowly - the longer it was bright, the slower.", u8"" },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
