#include "sequence.h"

extern void advanceTrack(short, short);

void resumeTrack(short seq, short track) {
    gSoundTracks[seq][track].playing = 1;
    gSoundTracks[seq][track].flags &= ~8;
}

void tickTrack(short seq, short track) {
    advanceTrack(seq, track);
}
