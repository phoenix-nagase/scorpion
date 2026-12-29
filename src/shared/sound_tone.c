#include "sequence.h"

extern unsigned char gBankStatus[], gProgramIndex;
extern SequenceTone *gSoundTones;
extern int selectSoundProgram(short, short);

int readToneAttributes(short bank, short program, short tone, SequenceTone *out) {
    if (gBankStatus[bank] == 1) {
        selectSoundProgram(bank, program);
        tone += gProgramIndex * 16;
        out->priority = gSoundTones[tone].priority;
        out->mode = gSoundTones[tone].mode;
        out->volume = gSoundTones[tone].volume;
        out->pan = gSoundTones[tone].pan;
        out->center = gSoundTones[tone].center;
        out->shift = gSoundTones[tone].shift;
        out->maxNote = gSoundTones[tone].maxNote;
        out->minNote = gSoundTones[tone].minNote;
        out->vibratoWidth = gSoundTones[tone].vibratoWidth;
        out->vibratoTime = gSoundTones[tone].vibratoTime;
        out->portamentoWidth = gSoundTones[tone].portamentoWidth;
        out->portamentoTime = gSoundTones[tone].portamentoTime;
        out->bendMin = gSoundTones[tone].bendMin;
        out->bendMax = gSoundTones[tone].bendMax;
        out->adsr1 = gSoundTones[tone].adsr1;
        out->adsr2 = gSoundTones[tone].adsr2;
        out->program = gSoundTones[tone].program;
        out->sample = gSoundTones[tone].sample;
        return 0;
    }
    return -1;
}

int writeToneAttributes(short bank, short program, short tone, SequenceTone *in) {
    if (gBankStatus[bank] == 1) {
        selectSoundProgram(bank, program);
        tone += gProgramIndex * 16;
        gSoundTones[tone].priority = in->priority;
        gSoundTones[tone].mode = in->mode;
        gSoundTones[tone].volume = in->volume;
        gSoundTones[tone].pan = in->pan;
        gSoundTones[tone].center = in->center;
        gSoundTones[tone].shift = in->shift;
        gSoundTones[tone].maxNote = in->maxNote;
        gSoundTones[tone].minNote = in->minNote;
        gSoundTones[tone].vibratoWidth = in->vibratoWidth;
        gSoundTones[tone].vibratoTime = in->vibratoTime;
        gSoundTones[tone].portamentoWidth = in->portamentoWidth;
        gSoundTones[tone].portamentoTime = in->portamentoTime;
        gSoundTones[tone].bendMin = in->bendMin;
        gSoundTones[tone].bendMax = in->bendMax;
        gSoundTones[tone].adsr1 = in->adsr1;
        gSoundTones[tone].adsr2 = in->adsr2;
        gSoundTones[tone].program = in->program;
        gSoundTones[tone].sample = in->sample;
        return 0;
    }
    return -1;
}
