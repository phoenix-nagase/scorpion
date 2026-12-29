#include "sequence.h"

extern unsigned char gVoiceKey, gVoiceCenter, gVoiceFine;
extern unsigned short gVoicePitchTable[];
extern unsigned char gProgramIndex, gVoiceTone;
extern SequenceTone *gSoundTones;

unsigned short currentVoicePitch(void) {
    short n = gVoiceKey + 60 - gVoiceCenter;
    short octave = n / 12;
    short note = n % 12;
    unsigned short fine = gVoiceFine / 8;
    unsigned short pitch;
    if (fine > 15) fine = 15;

    pitch = gVoicePitchTable[fine + (note << 4)];
    octave -= 5;
    if (octave > 0) pitch <<= octave;
    else if (octave < 0) pitch >>= -octave;
    return pitch;
}

unsigned short calculateVoicePitch(unsigned short key, unsigned short bend) {
    SequenceTone *tone = &gSoundTones[gVoiceTone + gProgramIndex * 16];
    short fine = (bend + tone->shift) / 8;
    int carry = 0;
    short octave, note, n;
    unsigned short pitch;
    if (fine >= 16) {
        carry = 1;
        fine -= 16;
    }
    n = carry + (key + 60 - tone->center);
    octave = n / 12;
    note = n % 12;
    pitch = gVoicePitchTable[(note << 4) + fine];
    octave -= 5;
    if (octave > 0) pitch <<= octave;
    else if (octave < 0) pitch >>= -octave;
    return pitch;
}
