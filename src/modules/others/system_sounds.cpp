#include "system_sounds.h"
#include "modules/others/audio.h"
#include <globals.h>

namespace {

inline bool systemSoundsOn() {
    // bruceConfig.soundEnabled (the master switch) is already checked inside _tone(),
    // this just adds the dedicated "System sounds" toggle on top of it.
    return bruceConfig.systemSoundsEnabled != 0;
}

// Small helper so every event below just lists (frequency, duration) pairs.
struct Note {
    unsigned int freqHz;
    unsigned long ms;
};

void playNotes(const Note *notes, size_t count, PlaybackMode mode = PLAYBACK_ASYNC) {
    for (size_t i = 0; i < count; i++) { _tone(notes[i].freqHz, notes[i].ms, mode); }
}

} // namespace

void soundSystemNavigate() {
    if (!systemSoundsOn()) return;
    // Tiny neutral tick, kept async + short so fast scrolling never feels laggy.
    _tone(1800, 6, PLAYBACK_ASYNC);
}

void soundSystemConfirm() {
    if (!systemSoundsOn()) return;
    static const Note notes[] = {
        {1100, 14},
        {1900, 20}
    };
    playNotes(notes, 2);
}

void soundSystemBack() {
    if (!systemSoundsOn()) return;
    static const Note notes[] = {
        {1500, 14},
        {900,  18}
    };
    playNotes(notes, 2);
}

void soundSystemError() {
    if (!systemSoundsOn()) return;
    static const Note notes[] = {
        {220, 60},
        {0,   30},
        {220, 60}
    };
    // Rare event (not inside a hot loop) - block so the double-buzz always plays in full.
    playNotes(notes, 3, PLAYBACK_BLOCKING);
}

void soundSystemSuccess() {
    if (!systemSoundsOn()) return;
    static const Note notes[] = {
        {523, 60}, // C5
        {659, 60}, // E5
        {784, 90}  // G5
    };
    playNotes(notes, 3, PLAYBACK_BLOCKING);
}

void soundSystemBoot() {
    if (!systemSoundsOn()) return;
    static const Note notes[] = {
        {523, 50}, // C5
        {784, 50}, // G5
        {1047, 80} // C6
    };
    // Boot jingle plays once and doesn't need to be ultra-snappy, blocking is fine here.
    playNotes(notes, 3, PLAYBACK_BLOCKING);
}

void soundSystemShutdown() {
    if (!systemSoundsOn()) return;
    // Mirror of soundSystemBoot(), same notes played in reverse and a touch slower/softer
    // so it reads as "powering down" rather than just the boot jingle backwards.
    static const Note notes[] = {
        {1047, 60}, // C6
        {784,  60}, // G5
        {523,  120} // C5
    };
    // Blocking on purpose: the device is about to cut power/sleep, so this must finish
    // playing before whatever comes next (powerOff()/deep sleep) actually happens.
    playNotes(notes, 3, PLAYBACK_BLOCKING);
}

void soundSystemFound() {
    if (!systemSoundsOn()) return;
    static const Note notes[] = {
        {1400, 10},
        {2200, 10}
    };
    playNotes(notes, 2);
}
