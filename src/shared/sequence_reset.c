#include "sequence.h"

extern void resumeSoundDriver(void);

void resetSequenceChannel(short seq, short track) {
    SoundTrack *t = &gSoundTracks[seq][track];
    resumeSoundDriver();
    t->program[t->channel] = t->channel;
    t->rpnLsb = 0;
    t->rpnMsb = 0;
    t->volume[t->channel] = 127;
    t->pan[t->channel] = 64;
    t->delta = readSequenceDelta(seq, track);
}
