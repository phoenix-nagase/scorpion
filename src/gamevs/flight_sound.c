#include "types.h"

typedef struct { u8 pad[0x1C4]; int size; short bank; } FlightBankDisc;
extern FlightBankDisc *gDiscBase;
extern short gFlightSoundBank;
extern int gMissionField1C, gDiscMono;
extern char gFlightBankOpenError[], gFlightBankReadyError[], gFlightSequenceTable[];
extern void ExitCriticalSection(void), initGameSoundRegisters(void);
extern int openSoundBankAtAlt(void *, int, int), finalizeSoundBank(int);
extern void bootPrintf(const char *, ...);
extern void setSequenceTable(void *, int, int), setSoundTickMode(int), SsInit(void);
extern void setMasterVolume(int, int), setSoundMix(int, int, int), setInputVolume(int, int, int);
extern void enableSoundMono(void), enableSoundStereo(void);

void initFlightSound(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int bank __asm__("$5");
    register int size __asm__("$6");
    register int value __asm__("$2");
    register int current __asm__("$3");

    ExitCriticalSection();
    initGameSoundRegisters();
    bank = gDiscBase->bank;
    size = gDiscBase->size;
    __asm__("" : "=r"(bank), "=r"(size) : "0"(bank), "1"(size)); /* FAKE(asm): preserve load and argument order */
    gFlightSoundBank = openSoundBankAtAlt((void *)0x801F6000, bank, size);
    if (gFlightSoundBank < 0) {
        bootPrintf(gFlightBankOpenError);
        return;
    }
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = finalizeSoundBank(gFlightSoundBank);
    current = gFlightSoundBank;
    if ((short)value != current) {
        bootPrintf(gFlightBankReadyError);
        return;
    }
    setSequenceTable(gFlightSequenceTable, 1, 1);
    setSoundTickMode(1);
    SsInit();
    setMasterVolume(127, 127);
    setSoundMix(0, 0, 1);
    setInputVolume(0, 128, 128);
    if (gMissionField1C) {
        enableSoundMono();
        gDiscMono = 1;
    } else {
        enableSoundStereo();
        gDiscMono = 0;
    }
}
