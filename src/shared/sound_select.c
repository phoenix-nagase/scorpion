#include "sequence.h"

extern unsigned char gBankStatus[], gSelectedBank, gSelectedProgram, gProgramIndex;
extern short gProgramLimit;
extern void *gBankHeaders[], *gSelectedHeader;
extern SoundProgram *gBankPrograms[], *gSoundPrograms;
extern SequenceTone *gBankTones[], *gSoundTones;

int selectSoundProgram(short bank, short program) {
    if ((unsigned short)bank >= 16) return -1;
    if (gBankStatus[bank] != 1) return -1;
    if (program < gProgramLimit) {
        gSelectedBank = bank;
        gSelectedProgram = program;
        gSelectedHeader = gBankHeaders[bank];
        gSoundPrograms = gBankPrograms[bank];
        gSoundTones = gBankTones[bank];
        gProgramIndex = *(unsigned char *)&gSoundPrograms[program].fields[0];
        return 0;
    }
    return -1;
}
