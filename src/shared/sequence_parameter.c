#include "sequence.h"

typedef struct {
    short attack, decay, level, sustain, release;
    short attackMode, sustainMode, releaseMode, descending;
} Envelope;

extern int readProgramAttributes(short, short, SoundProgram *);
extern int readToneAttributes(short, short, short, SequenceTone *);
extern int writeToneAttributes(short, short, short, SequenceTone *);
extern void applyToneParameter(short, short, short, SequenceTone, Envelope, short, unsigned char);

void applySequenceParameter(short seq, short track, unsigned char value) {
    SoundTrack *t = &gSoundTracks[seq][track];
    SoundProgram program;
    SequenceTone tone;
    Envelope env;
    int pad[6]; /* FAKE(pad): reserve track spill space */
    int i;
    short offset;
    unsigned char channel = t->channel;
    readProgramAttributes(t->bank, t->program[channel], &program);
    if (t->loopPending == 1 && !t->loopActive) {
        t->loopCount = value;
        t->loopActive = 1;
        t->delta = readSequenceDelta(seq, track);
        return;
    }
    if (t->nrpnMsb != 30 && t->nrpnMsb != 20) {
        t->nrpnLsb = value;
        t->nrpnCount++;
        t->delta = readSequenceDelta(seq, track);
        return;
    }
    if (t->rpnCount == 2) {
        if (!t->rpnLsb && !t->rpnMsb) {
            for (i = 0; i < program.tones; i++) {
                readToneAttributes(t->bank, t->program[channel], i, &tone);
                {
                    /* FAKE(asm): prepare the tone argument before the bend limit */
                    register int toneArg __asm__("$6") = (short)i;
                    __asm__ volatile("" : "=r"(value) : "0"(value), "r"(toneArg));
                }
                tone.bendMin = tone.bendMax = value & 127;
                writeToneAttributes(t->bank, t->program[channel], i, &tone);
            }
        }
        if (t->rpnLsb == 1 && !t->rpnMsb) {
            if (value > 64 && value < 128) {
                /* FAKE(asm): identify the track spill slot for the scheduler */
                __asm__ volatile("# halfword spill %2" : "=r"(value) : "0"(value), "m"(pad[0]));
                offset = value * 100 / 8192 * 8192;
            } else {
                __asm__ volatile("" ::: "memory"); /* FAKE(asm): keep the zero case separate */
                offset = 0;
            }
            for (i = 0; i < program.tones; i++) {
                readToneAttributes(t->bank, t->program[channel], i, &tone);
                tone.shift += offset;
                writeToneAttributes(t->bank, t->program[channel], i, &tone);
            }
        }
        if (t->rpnLsb == 2 && !t->rpnMsb) {
            if (value >= 64 && value < 128) offset = value * 6400;
            else offset = 0;
            for (i = 0; i < program.tones; i++) {
                readToneAttributes(t->bank, t->program[channel], i, &tone);
                tone.center += offset;
                writeToneAttributes(t->bank, t->program[channel], i, &tone);
            }
        }
        t->delta = readSequenceDelta(seq, track);
        t->rpnCount = 0;
    } else if (t->nrpnCount == 2) {
        if (t->nrpnMsb == 16) {
            for (i = 0; i < program.tones; i++) {
                applyToneParameter(t->bank, t->program[channel], i, tone, env, t->nrpnLsb, value);
            }
        } else {
            applyToneParameter(t->bank, t->program[channel], t->nrpnMsb, tone, env, t->nrpnLsb, value);
        }
        t->delta = readSequenceDelta(seq, track);
        t->nrpnCount = 0;
    } else {
        t->delta = readSequenceDelta(seq, track);
    }
}
