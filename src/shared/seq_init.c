#include "sequence.h"

extern int gSequenceTickRate;
extern int bootPrintf(const char *, ...);
extern char gSequenceVersionMessage[], gSequenceFormatMessage[];

void initSequence(short seq, short bank, unsigned char *data) {
    SoundTrack *t = gSoundTracks[seq];
    int first, i, tempo, hi, mid, lo;
    unsigned delta;
    t->resolution = 0;
    t->rpnLsb = 0;
    t->rpnMsb = 0;
    t->rpnCount = 0;
    t->nrpnLsb = 0;
    t->nrpnMsb = 0;
    t->nrpnCount = 0;
    t->channel = 0;
    t->initialDelta = 0;
    t->total = 0;
    t->initialTempo = 0;
    t->initialStep = 0;
    t->field46 = 0;
    t->playing = 0;
    t->delta = 0;
    t->loopPending = 0;
    t->loopCount = 0;
    t->loopActive = 0;
    t->field11 = 0;
    t->bank = bank;
    for (i = 0; i < 16; i++) {
        t->program[i] = i;
        t->pan[i] = 64;
        t->volume[i] = 127;
    }
    t->countdown = 1;
    t->left = 127;
    t->right = 127;
    t->cursor = data;
    if (*data == 0x53 || *data == 0x70) {
        t->cursor += 8;
        if (data[7] != 1) {
            bootPrintf(gSequenceVersionMessage);
            return;
        }
    } else bootPrintf(gSequenceFormatMessage);
    first = *t->cursor++;
    t->resolution = *t->cursor++ | (first << 8);
    hi = *t->cursor++;
    mid = *t->cursor++;
    lo = *t->cursor++;
    tempo = (hi << 16) | (mid << 8) | lo;
    t->initialTempo = tempo;
    if (60000000 % tempo > (int)(t->initialTempo >> 1)) t->initialTempo = 60000000 / tempo + 1;
    else t->initialTempo = 60000000 / tempo;
    t->tempo = t->initialTempo;
    t->cursor += 2;
    delta = readSequenceDelta(seq, 0);
    t->start = t->cursor;
    t->initialDelta = delta;
    t->delta = delta;
    t->loopStart = t->cursor;
    if (t->resolution * t->initialTempo * 10 < gSequenceTickRate * 60) {
        t->countdown = gSequenceTickRate * 600 / (t->resolution * t->initialTempo);
        t->step = t->countdown;
    } else {
        t->countdown = -1;
        t->step = t->resolution * t->initialTempo * 10 / (gSequenceTickRate * 60);
        if (t->resolution * t->initialTempo * 10 % (gSequenceTickRate * 60) > gSequenceTickRate * 30)
            t->step++;
    }
    t->initialStep = t->step;
}
