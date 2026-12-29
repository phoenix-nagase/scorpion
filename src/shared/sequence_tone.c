#include "sequence.h"

extern int readProgramAttributes(short, short, SoundProgram *);
extern int readToneAttributes(short, short, short, SequenceTone *);
extern int writeToneAttributes(short, short, short, SequenceTone *);

void setVibratoWidth(short seq, short track, unsigned char value) {
    SoundTrack *t = &gSoundTracks[seq][track];
    SoundProgram program;
    SequenceTone tone;
    int i;
    unsigned char channel = t->channel;
    readProgramAttributes(t->bank, t->program[channel], &program);
    for (i = 0; i < program.tones; i++) {
        readToneAttributes(t->bank, t->program[channel], i, &tone);
        tone.vibratoWidth = value;
        writeToneAttributes(t->bank, t->program[channel], i, &tone);
    }
    t->delta = readSequenceDelta(seq, track);
}

void setPortamentoTime(short seq, short track, unsigned char value) {
    SoundTrack *t = &gSoundTracks[seq][track];
    SoundProgram program;
    SequenceTone tone;
    int i;
    unsigned char channel = t->channel;
    readProgramAttributes(t->bank, t->program[channel], &program);
    for (i = 0; i < program.tones; i++) {
        readToneAttributes(t->bank, t->program[channel], i, &tone);
        tone.portamentoTime = value;
        writeToneAttributes(t->bank, t->program[channel], i, &tone);
    }
    t->delta = readSequenceDelta(seq, track);
}
