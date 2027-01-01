#include "selection_task.h"

extern short registerMenuCallback(void (*)());
typedef struct { u8 data[0x1C4]; int address; volatile u16 bank; } SelectionSound;
extern SelectionSound *gSelectionState;
extern u8 *gStockSoundBank, *gStockSequenceData, *gStockSequence, gStockSequenceTable[];
extern short gSelectionBankId, gSelectionSequence;
extern char gStockBankError[], gStockLoadError[], gStockSequenceError[];
extern short openSoundBankAtAlt(u8 *, short, int);
extern int bootPrintf(const char *, ...);
extern short finalizeSoundBank(short), openSequence(u8 *, short);
extern void setSequenceTable(u8 *, int, int), setSoundTickMode(int), SsInit(void);
extern void setMasterVolume(int, int), setSequenceVolume(short, int, int);
extern void updateStockVisibility(SelectionTask *);
short gStockCallbackCE8;
extern void updateStockLabel(SelectionTask *);
short gStockCallbackCEC;
extern void updateStockMark(SelectionTask *);
short gStockCallbackCF0;
extern void updateStockArrows(SelectionTask *);
short gStockCallbackCF4;
extern void updateStockBars(SelectionTask *);
short gStockCallbackCFC;
extern void updateStockActions(SelectionTask *);
short gStockCallbackCF8;
extern void updateStockCount(SelectionTask *);
short gStockCallbackD00;
extern void updateStockFull(SelectionTask *);
short gStockCallbackD04;
extern void updateStockView(SelectionTask *);
short gStockCallbackD34;
extern void updateStockModel(SelectionTask *);
short gStockCallbackD38;
extern void updateStockPrice(SelectionTask *);
short gStockCallbackD3C;
extern void animateStockPrompt(SelectionTask *);
short gStockCallbackD40;

void registerStockCallbacks(void) {
    register int address __asm__("$6"); /* FAKE(asm): stage bank arguments */
    register SelectionSound *s __asm__("$3");
    register u8 *source __asm__("$4"), *sequence __asm__("$3");
    register u16 bank __asm__("$5");
    gStockCallbackCE8 = registerMenuCallback(updateStockVisibility);
    gStockCallbackCEC = registerMenuCallback(updateStockLabel);
    gStockCallbackCF0 = registerMenuCallback(updateStockMark);
    gStockCallbackCF4 = registerMenuCallback(updateStockArrows);
    gStockCallbackCFC = registerMenuCallback(updateStockBars);
    gStockCallbackCF8 = registerMenuCallback(updateStockActions);
    gStockCallbackD00 = registerMenuCallback(updateStockCount);
    gStockCallbackD04 = registerMenuCallback(updateStockFull);
    gStockCallbackD34 = registerMenuCallback(updateStockView);
    gStockCallbackD38 = registerMenuCallback(updateStockModel);
    gStockCallbackD3C = registerMenuCallback(updateStockPrice);
    gStockCallbackD40 = registerMenuCallback(animateStockPrompt);
    s = gSelectionState;
    source = gStockSoundBank;
    bank = s->bank;
    address = s->address;
    sequence = gStockSequenceData;
    gStockSequence = sequence;
    gSelectionBankId = openSoundBankAtAlt(source, bank, address);
    if (gSelectionBankId < 0) bootPrintf(gStockBankError);
    gSelectionBankId = finalizeSoundBank(gSelectionBankId);
    if (gSelectionBankId < 0) bootPrintf(gStockLoadError);
    setSequenceTable(gStockSequenceTable, 1, 1);
#ifdef REGION_EUR
    setSoundTickMode(0x1032);
#else
    setSoundTickMode(0x103C);
#endif
    gSelectionSequence = openSequence(gStockSequence, gSelectionBankId);
    if (gSelectionSequence < 0) bootPrintf(gStockSequenceError);
    SsInit();
    setMasterVolume(127, 127);
    setSequenceVolume(gSelectionSequence, 127, 127);
}
