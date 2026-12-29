#include "voice.h"

typedef struct { short field0, left, right, value; } Volume;
extern Volume gTrackVolumes[];
extern unsigned char gBankStatus[], gVoiceKeepActive, gSoundBlockTable[];
extern short gVoiceMode, gSequenceState, gOpenBankCount, gReverbLeft, gReverbRight;
extern short gVoiceReverbLow, gVoiceReverbHigh, gVoiceBankMode, gProgramLimit;
extern int gReverbMask, gReverbMode;
extern void setSpuTransferActive(int);
extern int SpuInitMalloc(int, void *);
extern void flushSoundVoices(void);

void initSoundVoices(unsigned char count) {
    unsigned short i, offset;
    unsigned n;
    setSpuTransferActive(0);
    gVoiceMode = 0;
    gSequenceState = 0;
    SpuInitMalloc(32, gSoundBlockTable);
    for (i = 0; i < 192; i++) ((short *)gVoiceShadow)[i] = 0;
    for (i = 0; i < 24; i++) gVoiceDirty[i] = 0;
    gOpenBankCount = 0;
    for (i = 0; i < 16; i++) gBankStatus[i] = 0;
    n = count;
    if (n >= 24) gVoiceCount = 24;
    else gVoiceCount = n;
    for (i = 0; i < gVoiceCount; i++) {
        unsigned short *reg;
        offset = i * 8;
        gVoiceChannels[i].age = 24;
        gVoiceChannels[i].priority = 255;
        gVoiceChannels[i].active = 0;
        gVoiceChannels[i].level = 0;
        gVoiceChannels[i].field6 = 0;
        gVoiceChannels[i].sequence = -1;
        gVoiceChannels[i].fieldC = 0;
        gVoiceChannels[i].program = 0;
        gVoiceChannels[i].sample = 255;
        reg = (unsigned short *)gVoiceRegisters + offset;
        reg[3] = 0x200;
        reg[2] = 0x1000;
        reg[4] = 0x80ff;
        reg[0] = 0;
        reg[1] = 0;
        reg[5] = 0x4000;
        gCurrentVoice = i;
        /* FAKE(asm): reload the selected voice before computing masks. */
        __asm__("" ::: "memory");
        stopVoice();
    }
    for (i = 0; i < 33; i++) {
        gTrackVolumes[i].field0 = 127;
        gTrackVolumes[i].left = 127;
        gTrackVolumes[i].right = 127;
        gTrackVolumes[i].value = 64;
    }
    gReverbLeft = 0x3fff;
    gReverbRight = 0x3fff;
    gKeyOnLow = 0;
    gKeyOnHigh = 0;
    gKeyOffLow = 0;
    gVoiceReverbLow = 0;
    gVoiceReverbHigh = 0;
    gReverbMask = 0;
    gReverbMode = 0;
    gVoiceKeepActive = 0;
    gVoiceBankMode = 0;
    gProgramLimit = 128;
    flushSoundVoices();
}
