#include "sequence.h"

extern short gSequenceState;
extern void silenceSequence(int);

void clearSequenceState(void) {
    gSequenceState = 0;
}

void pauseTrack(short seq, short track) {
    SoundTrack *t = &gSoundTracks[seq][track];
    silenceSequence(seq);
    t->playing = 0;
    gSoundTracks[seq][track].flags &= ~2;
}

void clearTrackMode(short seq, short track) {
    gSoundTracks[seq][track].playing = 0;
    gSoundTracks[seq][track].flags &= ~0x100;
}
