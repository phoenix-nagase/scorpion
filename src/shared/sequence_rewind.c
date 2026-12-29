#include "sequence.h"

extern void silenceSequence(int);
extern void rewindTrack(short, short);

void stopSequence(short seq) {
    gSoundTracks[seq][0].flags &= ~1;
    gSoundTracks[seq][0].flags &= ~2;
    gSoundTracks[seq][0].flags &= ~8;
    gSoundTracks[seq][0].flags |= 4;
    rewindTrack(seq, 0);
}

void stopSequenceTrack(short seq, short track) {
    gSoundTracks[seq][track].flags &= ~1;
    gSoundTracks[seq][track].flags &= ~2;
    gSoundTracks[seq][track].flags &= ~8;
    gSoundTracks[seq][track].flags |= 4;
    rewindTrack(seq, track);
}

void rewindTrack(short seq, short track) {
    SoundTrack *t = &gSoundTracks[seq][track];
    int i;
    silenceSequence((track << 8) | seq);
    t->playing = 0;
    t->total = 0;
    t->loopPending = 0;
    t->rpnLsb = 0;
    t->rpnMsb = 0;
    t->rpnCount = 0;
    t->nrpnLsb = 0;
    t->nrpnMsb = 0;
    t->nrpnCount = 0;
    t->channel = 0;
    t->field46 = 0;
    t->loopPending = 0;
    t->loopCount = 0;
    t->loopActive = 0;
    t->field11 = 0;
    t->delta = t->initialDelta;
    t->tempo = t->initialTempo;
    t->step = t->initialStep;
    t->cursor = t->start;
    t->loopStart = t->start;
    for (i = 0; i < 16; i++) {
        t->program[i] = i;
        t->pan[i] = 64;
        t->volume[i] = 127;
    }
    t->left = 127;
    t->right = 127;
}
