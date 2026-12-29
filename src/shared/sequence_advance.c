#include "sequence.h"

extern void advanceTrack(short, short);
extern void processTrackEvent(short, short);

void resumeTrack(short seq, short track) {
    gSoundTracks[seq][track].playing = 1;
    gSoundTracks[seq][track].flags &= ~8;
}

void tickTrack(short seq, short track) {
    advanceTrack(seq, track);
}

void advanceTrack(short seq, short track) {
    SoundTrack *t = &gSoundTracks[seq][track];
    int total;
    int delta = t->delta;
    int step = t->step;
    if (delta - step > 0) {
        if (t->countdown > 0) {
            t->countdown--;
        } else if (!t->countdown) {
            t->countdown = t->step;
            t->delta--;
        } else {
            t->delta -= t->step;
        }
    } else {

        if (delta <= t->step) {
            total = delta;
            do {
                do {
                    processTrackEvent(seq, track);
                } while (!t->delta);
                total += t->delta;
            } while (total < t->step);
            t->delta = total - t->step;
        }
    }
}
