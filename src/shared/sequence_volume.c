#include "sequence.h"

extern void setTrackVolume(short, unsigned short, unsigned short, short);
void applySequenceVolume(short, short, short, short);

void setSequenceVolume(short seq, short left, short right) {
    applySequenceVolume(seq, 0, left, right);
}

void setSongVolume(short seq, short track, short left, short right) {
    applySequenceVolume(seq, track, left, right);
}

void applySequenceVolume(short seq, short track, short left, short right) {
    SoundTrack *t = &gSoundTracks[seq][track];
    t->field72 = left;
    t->field74 = right;
    setTrackVolume(seq, left, right, 0);
}
