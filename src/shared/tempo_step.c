#include "sequence.h"

extern int gSequenceTickRate;

void adjustTrackTempo(short seq, short track) {
    SoundTrack *t = &gSoundTracks[seq][track];
    t->tempoTicks--;
    if (t->tempoStep > 0) {
        if (t->tempoTicks % t->tempoStep) return;
        if (t->tempo <= t->targetTempo) {
            if (t->tempo < t->targetTempo) t->tempo++;
        }
        else t->tempo--;
    } else {
        if (t->tempo > t->targetTempo) {
            t->tempo += t->tempoStep;
            if (t->tempo < t->targetTempo) t->tempo = t->targetTempo;
        } else if (t->tempo < t->targetTempo) {
            t->tempo -= t->tempoStep;
            if (t->tempo > t->targetTempo) t->tempo = t->targetTempo;
        }
    }
    t->step = (t->resolution * t->tempo * 10) / (gSequenceTickRate * 60);
    if (t->step <= 0) t->step = 1;
    if (!t->tempoTicks || t->tempo == t->targetTempo) {
        gSoundTracks[seq][track].flags &= ~64;
        gSoundTracks[seq][track].flags &= ~128;
    }
}
