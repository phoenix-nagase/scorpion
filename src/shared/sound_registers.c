extern void ResetCallback(void), SpuInit(void), SpuInitHot(void), initSoundVoices(int);
extern int GetVideoMode(void);
extern unsigned short gDefaultVoiceRegisters[], gDefaultSpuRegisters[];
extern void (*gSequenceCallbacks[][16])(short, short, unsigned char);
extern int gSequenceTickRate, gSoundUsesRestart, gSoundTimer, gSoundTickCounter, gSoundTickActive;
extern int gSoundVideoMode, gSequenceBusy;
extern unsigned int gSequenceMask;
extern void (*gPreviousTickHandler)(void);

void initSoundRegisters(int hot) {
    volatile unsigned short *regs;
    int i, j;
    ResetCallback();
    if (!hot) SpuInit();
    else SpuInitHot();
    regs = (volatile unsigned short *)0x1F801C00;
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 8; j++) *regs++ = gDefaultVoiceRegisters[j];
    }
    regs = (volatile unsigned short *)0x1F801D80;
    for (i = 0; i < 16; i++) *regs++ = gDefaultSpuRegisters[i];
    initSoundVoices(24);
    for (j = 0; j < 32; j++) {
        for (i = 15; i >= 0; i--) gSequenceCallbacks[j][i] = 0;
    }
    gSequenceTickRate = 60;
    gSequenceMask = 0;
    gSoundUsesRestart = 0;
    gSoundTimer = -1;
    gSoundTickCounter = 0;
    gSoundTickActive = 0;
    gPreviousTickHandler = 0;
    gSoundVideoMode = GetVideoMode();
    gSequenceBusy = 0;
}
