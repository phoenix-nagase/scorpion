#include "sequence.h"

extern short bendSequenceNote(int, int, int, int);

void handlePitchBend(short seq, short track) {
    SoundTrack *t = &gSoundTracks[seq][track];
    unsigned char value = *t->cursor++;
    bendSequenceNote((track << 8) | seq, t->bank, t->channel[t->program], value);
    t->delta = readSequenceDelta(seq, track);
}
