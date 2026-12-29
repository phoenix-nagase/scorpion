#include "sequence.h"

extern void setTrackVolume(short, short, short, short);

void playSequenceTrack(short seq, short track) {
    SoundTrack *t = &gSoundTracks[seq][track];
    t->field44 = 1;
    t->field46 = 0;
    setTrackVolume(seq, 127, 127, track);
    gSoundTracks[seq][track].flags &= ~0x100;
    gSoundTracks[seq][track].flags &= ~8;
    gSoundTracks[seq][track].flags &= ~2;
    gSoundTracks[seq][track].flags &= ~4;
    gSoundTracks[seq][track].flags &= ~0x200;
    t->playing = 1;
    gSoundTracks[seq][track].flags |= 1;
}
