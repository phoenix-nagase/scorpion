#include "sequence.h"

extern int readProgramAttributes(short, short, SoundProgram *);
extern int readToneAttributes(short, short, short, SequenceTone *);
extern int writeToneAttributes(short, short, short, SequenceTone *);

void setSequenceToneMode(short seq, short track, unsigned char value) {
    SoundTrack *t = &gSoundTracks[seq][track];
    SoundProgram program;
    SequenceTone tone;
    int i;
    unsigned char channel = t->channel;
    readProgramAttributes(t->bank, t->program[channel], &program);
    if (value < 64) {
        for (i = 0; i < program.tones; i++) {
            readToneAttributes(t->bank, t->program[channel], i, &tone);
            tone.mode = 2;
            writeToneAttributes(t->bank, t->program[channel], i, &tone);
        }
    } else if (value >= 64 && value < 128) {
        for (i = 0; i < program.tones; i++) {
            readToneAttributes(t->bank, t->program[channel], i, &tone);
            tone.mode = 0;
            writeToneAttributes(t->bank, t->program[channel], i, &tone);
        }
    }
    t->delta = readSequenceDelta(seq, track);
}
