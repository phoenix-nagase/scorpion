#include "sequence.h"

extern int gSequenceTickRate;
extern void playSequenceTrack(short, short);
extern void silenceSequence(int, short);

void handleSequenceMeta(short seq, short track, unsigned char type) {
    SoundTrack *t = &gSoundTracks[seq][track];
    unsigned char hi, mid, lo;
    unsigned step, remainder, rate;
    /* FAKE(asm): keep the resolution product in the tempo register. */
    register unsigned product __asm__("$6");
    switch (type) {
    case 0x51:
        hi = *t->cursor++;
        mid = *t->cursor++;
        lo = *t->cursor++;
        t->tempo = 60000000 / ((hi << 16) | (mid << 8) | lo);
        product = t->resolution * t->tempo;
        rate = gSequenceTickRate;
        if (product * 10 < rate * 60) {
            t->step = t->countdown = rate * 600 / product;
        } else {
            /* FAKE(asm): reload the track fields for this division. */
            __asm__("" ::: "memory");
            step = t->resolution * t->tempo * 10 / (rate * 60);
            /* FAKE(asm): reload the track fields for this division. */
            __asm__("" ::: "memory");
            remainder = t->resolution * t->tempo * 10 % (rate * 60);
            t->countdown = -1;
            t->step = step;
            if (remainder > rate * 30) t->step++;
        }
        t->delta = readSequenceDelta(seq, track);
        break;
    case 0x2f:
        t->field46++;
        if (!t->field44) {
            t->total = 0;
            t->loopPending = 0;
            t->delta = 0;
            t->cursor = t->start;
        } else if (t->field46 < t->field44) {
            t->total = 0;
            t->loopPending = 0;
            t->delta = 0;
            t->cursor = t->start;
            t->loopStart = t->start;
        } else {
            gSoundTracks[seq][track].flags &= ~1;
            gSoundTracks[seq][track].flags &= ~8;
            gSoundTracks[seq][track].flags &= ~2;
            gSoundTracks[seq][track].flags |= 0x200;
            gSoundTracks[seq][track].flags |= 4;
            t->playing = 0;
            t->loopStart = t->start;
            if (*(unsigned char *)t != 255) {
                t->playing = 0;
                playSequenceTrack(*(unsigned char *)t, track);
            }
            silenceSequence((track << 8) | seq, track);
            t->delta = t->step;
        }
        break;
    }
}
