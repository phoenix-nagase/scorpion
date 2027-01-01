#include "stop_menu.h"
#include "scene.h"

extern void ResetCallback(void);
extern int ResetGraph(int);
extern void CdInit(void);
extern void initStopPad(void);
extern void InitGeom(void);
extern void initGameSoundRegisters(void);
extern int *gSharedState;
extern void initStopDebug(void);
extern void initMenuCamera(void);
extern void initMenuLights(void);
extern void initStopLine(void);
extern void EnterCriticalSection(void), ExitCriticalSection(void);
extern int openSpuEvent(int, int, int, void *);
extern int enableSpuEvent(int);
extern void setSoundCounter(int, int, int);
extern void gsInitGraph(int, int, int, int, int);
extern void gsDefineBuffers(short, short, short, short);
extern SelectionOT gStopOT[];
extern unsigned gStopTags[][4];
extern GpuDisplayEnv gGsDisplayEnv;
#ifdef REGION_EUR
extern int SetVideoMode(int);
#endif
extern void initStopAudio(void), initStopObjects(void), resetStopState(void);

void initStopScreen(void) {
    ResetCallback();
#ifdef REGION_EUR
    SetVideoMode(1);
#endif
    ResetGraph(0);
    CdInit();
    initStopPad();
    InitGeom();
    initGameSoundRegisters();
    gSharedState = (int *)0x80010000;
    initStopAudio();
    initStopObjects();
    resetStopState();
    EnterCriticalSection();
    enableSpuEvent(openSpuEvent(0xF2000001, 2, 8192, 0));
    setSoundCounter(0xF2000001, 0x7FFF, 4096);
    ExitCriticalSection();
    gsInitGraph(320, 240, 0, 0, 0);
    gsDefineBuffers(0, 0, 0, 240);
    gStopOT[0].depth = 2;
    gStopOT[0].tags = gStopTags[0];
    gStopOT[1].depth = 2;
    gStopOT[1].tags = gStopTags[1];
    initMenuCamera();
    initMenuLights();
    initStopDebug();
    gGsDisplayEnv.screen.x = 2;
#ifdef REGION_EUR
    gGsDisplayEnv.screen.y = 24;
    gGsDisplayEnv.screen.w = 256;
    gGsDisplayEnv.screen.h = 240;
#endif
    SetDispMask(1);
}

extern u16 gStopTracks[], *gStopPlaylist;
extern int gMenuCdState, gMenuCdSync, gMenuCdMono, gStopCdActive;
extern void initMenuPlaylist(u16 *);
extern void enableSoundMono(void), enableSoundStereo(void);
extern void setMasterVolume(int, int);
extern void setSoundMix(int, int, int);
extern void setInputVolume(int, int, int);
extern void setLoaderSpuMode(int);

void initStopAudio(void) {
    gStopCdActive = 0;
    gStopPlaylist = gStopTracks;
    initMenuPlaylist(gStopPlaylist);
    gMenuCdState = 0;
    gMenuCdSync = 0;
    if (gSharedState[7] == 1) {
        enableSoundMono();
        gMenuCdMono = 1;
    } else {
        enableSoundStereo();
        gMenuCdMono = 0;
    }
    setMasterVolume(127, 127);
    setSoundMix(0, 0, 1);
    setInputVolume(0, 127, 127);
    setLoaderSpuMode(0);
}

extern int gStopDone;
extern int *gMenuResources[];
extern void initStopResources(void);
extern int uploadMenuTim(int *);
extern void initStopScripts(void);
extern void initStopRows(MenuObject *), initStopImage(MenuObject *);

void initStopObjects(void) {
    int i;
    gStopDone = 0;
    initStopResources();
    uploadMenuTim(gMenuResources[0]);
    uploadMenuTim(gMenuResources[1]);
    uploadMenuTim(gMenuResources[2]);
    uploadMenuTim(gMenuResources[3]);
    uploadMenuTim(gMenuResources[4]);
    uploadMenuTim(gMenuResources[5]);
    uploadMenuTim(gMenuResources[6]);
    initStopScripts();
    for (i = 0; i < 16; i++) gStopObjects[i].flags = 0;
    initStopRows(&gStopObjects[1]);
    initStopImage(&gStopObjects[0]);
}

extern int gStopFrame, gStopTimer, gStopPaused, gStopDebug;
extern int gStopFreeze, gStopPan, gStopPanY, gStopPanX;
extern int gStopMaxScanline, gStopTextureCounter, gStopCounter4, gStopCounter3;
extern int gStopCounter2, gStopCounter1, gStopCounter0, gStopDrawError;
extern int gStopState, gStopPadHeld, gStopPadPressed, gStopPadRepeat;
extern int gStopBuffer;
extern unsigned gStopRepeatFrames;

void resetStopState(void) {
    gStopFrame = 0;
    gStopTimer = 0;
    gStopPaused = 0;
    gStopDebug = 0;
    gStopFreeze = 1;
    gStopPan = 0;
    gStopPanY = 0;
    gStopPanX = 0;
    gStopMaxScanline = 0;
    gStopTextureCounter = 0;
    gStopCounter4 = 0;
    gStopCounter3 = 0;
    gStopCounter2 = 0;
    gStopCounter1 = 0;
    gStopCounter0 = 0;
    gStopDrawError = 0;
    gStopState = 0;
    gStopPadHeld = 0;
    gStopPadPressed = 0;
    gStopPadRepeat = 0;
    gStopRepeatFrames = 0;
    gStopBuffer = 0;
    initStopLine();
}
