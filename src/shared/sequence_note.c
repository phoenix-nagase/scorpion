#include "sequence.h"

extern void startSequenceNote(short, short, int, int, unsigned short, int);
extern void stopSequenceNote(short, short, int, int);

void handleSequenceNote(short seq, short track, unsigned char note, unsigned char velocity) {
    SoundTrack *t = &gSoundTracks[seq][track];
    unsigned char channel = t->channel;
    unsigned short volume = velocity * t->volume[channel] / 127;
    unsigned char pan = t->pan[channel];
    if (velocity) {
        startSequenceNote(seq | (track << 8), t->bank, t->program[channel], note, volume, pan);
    } else {
        stopSequenceNote(seq | (track << 8), t->bank, t->program[channel], note);
    }
}

void changeSequenceProgram(short seq, short track, unsigned char program) {
    SoundTrack *t = &gSoundTracks[seq][track];
    t->program[t->channel] = program;
    t->delta = readSequenceDelta(seq, track);
}
