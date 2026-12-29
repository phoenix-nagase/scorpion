#include "sequence.h"

extern unsigned char gBankStatus[];
extern SoundProgram *gSoundPrograms;
extern int selectSoundProgram(short, short);

int readProgramAttributes(short bank, short program, SoundProgram *out) {
    if (gBankStatus[bank] == 1) {
        selectSoundProgram(bank, program);
        out->tones = gSoundPrograms[program].tones;
        out->volume = gSoundPrograms[program].volume;
        out->priority = gSoundPrograms[program].priority;
        out->mode = gSoundPrograms[program].mode;
        out->pan = gSoundPrograms[program].pan;
        out->attributes = gSoundPrograms[program].attributes;
        return 0;
    }
    return -1;
}
