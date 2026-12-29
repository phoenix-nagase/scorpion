#include "sequence.h"

void setupTrackFade(short, short, short, unsigned);

void fadeSequence(short seq, short amount, unsigned ticks) {
    setupTrackFade(seq, 0, amount, ticks);
    gSoundTracks[seq][0].flags |= 32;
    gSoundTracks[seq][0].flags &= ~16;
}

void fadeSequenceTrack(short seq, short track, short amount, unsigned ticks) {
    setupTrackFade(seq, track, amount, ticks);
    gSoundTracks[seq][track].flags |= 32;
    gSoundTracks[seq][track].flags &= ~16;
}

void setupTrackFade(short seq, short track, short amount, unsigned ticks) {
    SoundTrack *t = &gSoundTracks[seq][track];
    unsigned magnitude;
    if (t->flags & 4) return;
    if (t->flags & 256) return;
    if (amount == 0) return;
    magnitude = amount < 0 ? -amount : amount;
    t->fadeAmount = amount;
    t->field94 = ticks;
    t->fadeValue = amount;
    t->fadeTicks = ticks;
    if (magnitude < ticks) t->fadeStep = ticks / magnitude;
    else t->fadeStep = -(magnitude / ticks);
}
