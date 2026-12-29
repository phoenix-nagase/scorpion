#include "sequence.h"

extern void (*gSequenceCallbacks[][16])(short, short, unsigned char);

void setNrpnLsb(short seq, short track, unsigned char value) {
    SoundTrack *t = &gSoundTracks[seq][track];
    if (t->loopPending == 1 && !t->loopActive) {
        t->loopCount = value;
        t->loopActive = 1;
    } else if (t->nrpnMsb != 30 && t->nrpnMsb != 20) {
        t->nrpnLsb = value;
        t->nrpnCount++;
    }
    if (t->nrpnMsb == 40 && gSequenceCallbacks[seq][track]) {
        gSequenceCallbacks[seq][track](seq, track, value);
    }
    t->delta = readSequenceDelta(seq, track);
}

void setNrpnMsb(short seq, short track, unsigned char value) {
    SoundTrack *t = &gSoundTracks[seq][track];
    switch (value) {
    case 20:
        t->nrpnMsb = value;
        t->loopPending = 1;
        t->delta = readSequenceDelta(seq, track);
        t->loopStart = t->cursor;
        break;
    case 30:
        t->nrpnMsb = value;
        if (t->loopCount < 127) {
            t->loopCount--;
            t->delta = readSequenceDelta(seq, track);
            if (t->loopCount) t->cursor = t->loopStart;
            else t->loopActive = 0;
        } else {
            readSequenceDelta(seq, track);
            t->delta = 0;
            t->cursor = t->loopStart;
        }
        break;
    default:
        t->nrpnMsb = value;
        t->nrpnCount++;
        t->delta = readSequenceDelta(seq, track);
    }
}

void setRpnLsb(short seq, short track, unsigned char value) {
    SoundTrack *t = &gSoundTracks[seq][track];
    t->rpnLsb = value;
    t->rpnCount++;
    t->delta = readSequenceDelta(seq, track);
}

void setRpnMsb(short seq, short track, unsigned char value) {
    SoundTrack *t = &gSoundTracks[seq][track];
    t->rpnMsb = value;
    t->rpnCount++;
    t->delta = readSequenceDelta(seq, track);
}
