#include "sequence.h"

unsigned int readSequenceDelta(short seq, short track) {
    SoundTrack *t = &gSoundTracks[seq][track];
    unsigned int value = *t->cursor++;
    unsigned char byte;
    if (!value) return 0;
    if (value & 128) {
        value &= 127;
        do {
            byte = *t->cursor++;
            value = (value << 7) + (byte & 127);
        } while (byte & 128);
    }
    t->total += value * 10;

    return value * 10;
}

extern void configureSoundDriver(int);

void startSoundDriver(void) {
    configureSoundDriver(1);
}

void resumeSoundDriver(void) {
    configureSoundDriver(0);
}
