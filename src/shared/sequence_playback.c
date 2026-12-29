#include "sequence.h"

extern void setTrackVolume(short, unsigned short, unsigned short, short);
void setTrackPlayback(short, short, unsigned char, short);

void setSequencePlayback(short seq, unsigned char mode, short repeats) {
    setTrackPlayback(seq, 0, mode, repeats);
}

void setSequenceTrackPlayback(short seq, short track, unsigned char mode, short repeats) {
    setTrackPlayback(seq, track, mode, repeats);
}

void restartSequenceTrack(short seq, short track, short repeats) {
    SoundTrack *t = &gSoundTracks[seq][track];
    gSoundTracks[seq][track].flags &= ~0x200;
    gSoundTracks[seq][track].flags &= ~4;
    gSoundTracks[seq][track].flags |= 1;
    t->field44 = repeats;
    t->field46 = 0;
    t->cursor = t->start;
    setTrackVolume(seq | (track << 8), t->field72, t->field74, 0);
}

void setTrackPlayback(short seq, short track, unsigned char mode, short repeats) {
    SoundTrack *t = &gSoundTracks[seq][track];
    gSoundTracks[seq][track].flags &= ~0x200;
    gSoundTracks[seq][track].flags &= ~4;
    t->field44 = repeats;
    if (mode == 1) {
        gSoundTracks[seq][track].flags |= 1;
        t->field46 = 0;
        t->playing = 1;
        setTrackVolume(seq | (track << 8), t->field72, t->field74, 0);
    } else if (mode == 0) {
        gSoundTracks[seq][track].flags |= 2;
    }
}
