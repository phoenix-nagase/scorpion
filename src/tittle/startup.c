#include "gpu.h"
#include "scene.h"

extern void ResetCallback(void), CdInit(void), initPadBuffers(void), gsInitGeometry(void);
extern void initGameSoundRegisters(void), initMenuCards(void), ResetGraph(int), SetGraphDebug(int);
extern void gsInitGraph(int, int, int, int, int), gsDefineBuffers(int, int, int, int);
extern void EnterCriticalSection(void), ExitCriticalSection(void);
extern int openSpuEvent(int, int, int, void *), enableSpuEvent(int);
extern void setSoundCounter(int, int, int);
extern void initMenuScreen(void), resetTitleState(void), initTitleSettings(void), initTitleBank(void);
extern void initTitleSequence(void), initTitleAudio(void), initMenuCamera(void), initMenuLights(void);
extern SelectionOT gTitleOT[];
extern unsigned gTitleTags[][4], gTitleClearRow[];
extern GpuDisplayEnv gGsDisplayEnv;
extern int MoveImage(GpuRect *, int, int);

void initTitleScreen(void) {
    int i;
    GpuRect row;
    ResetCallback();
    CdInit();
    initPadBuffers();
    gsInitGeometry();
    initGameSoundRegisters();
    initMenuCards();
    ResetGraph(0);
    SetGraphDebug(0);
    gsInitGraph(640, 480, 1, 0, 0);
    gsDefineBuffers(0, 0, 0, 0);
    EnterCriticalSection();
    enableSpuEvent(openSpuEvent(0xF2000001, 2, 8192, 0));
    setSoundCounter(0xF2000001, 0x7FFF, 4096);
    ExitCriticalSection();
    initMenuScreen();
    resetTitleState();
    initTitleSettings();
    initTitleBank();
    initTitleSequence();
    initTitleAudio();
    gTitleOT[0].depth = 2;
    gTitleOT[0].tags = gTitleTags[0];
    gTitleOT[1].depth = 2;
    gTitleOT[1].tags = gTitleTags[1];
    initMenuCamera();
    initMenuLights();
    for (i = 0; i < 320; i++) gTitleClearRow[i] = 0;
    row.x = 0;
    row.y = 0;
    row.w = 640;
    row.h = 1;
    LoadImage(&row, gTitleClearRow);
    for (i = 1; i < 480; i++) {
        MoveImage(&row, 0, i);
        DrawSync(0);
    }
    gGsDisplayEnv.screen.x = 2;
    SetDispMask(1);
}

extern u16 gTitleTracks[], *gTitlePlaylist;
extern int gMenuCdState, gMenuCdSync, gMenuCdMono, gTitleCdActive;
extern void initMenuPlaylist(u16 *);
extern void setMasterVolume(int, int);
extern void setSoundMix(int, int, int);
extern void setInputVolume(int, int, int);
extern void setLoaderSpuMode(int);
extern int *gSharedState;

void initTitleAudio(void) {
    gTitleCdActive = 0;
    gTitlePlaylist = gTitleTracks;
    initMenuPlaylist(gTitlePlaylist);
    gMenuCdState = 0;
    gMenuCdSync = 0;
    if (gSharedState[7] == 1) gMenuCdMono = 1;
    else gMenuCdMono = 0;
    setMasterVolume(127, 127);
    setSoundMix(0, 0, 1);
    setInputVolume(0, 127, 127);
    setLoaderSpuMode(0);
}

extern u8 gTitleSequenceTable[], gTitleSequenceData[], *gTitleBankHead, *gTitleBank;
extern short gTitleBankId, gTitleSequence;
extern void setSequenceTable(u8 *, int, int), setSoundTickMode(int);
extern short SsVabOpenHead(u8 *, short), func_8004B3C8(u8 *, short);
extern void transferSoundBank(u8 *, short);
extern short SsVabTransCompleted(short);
extern void SsInit(void), func_8004AD7C(void), func_8004AD90(void);
extern void setSequenceVolume(short, int, int), setSequencePlayback(short, int, int);

void initTitleSequence(void) {
    setSequenceTable(gTitleSequenceTable, 1, 1);
    setSoundTickMode(1);
    gTitleBankId = SsVabOpenHead(gTitleBankHead, -1);
    transferSoundBank(gTitleBank, gTitleBankId);
    SsVabTransCompleted(1);
    gTitleSequence = func_8004B3C8(gTitleSequenceData, gTitleBankId);
    SsInit();
    if (gSharedState[7]) func_8004AD7C();
    else func_8004AD90();
    setMasterVolume(127, 127);
    setSequenceVolume(gTitleSequence, 127, 127);
    setSequencePlayback(gTitleSequence, 1, 1);
}
