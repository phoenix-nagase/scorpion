#include "gpu.h"

extern void initTitleScreen(void), stopSoundCounter(int), updateTitlePad(void);
extern void runTitleFrame(void), updateMenuPlaylist(void), stopSoundVoice(short);
extern void stopSequence(short), setLoaderSpuMode(int), setMasterVolume(int, int);
extern void setSequenceVolume(short, int, int), closeSequence(short), SsVabClose(short);
extern void stopSoundTick(void), closeSoundDriver(void), disableCounterIrq(void);
extern void stopPadState(void), StopCallback(void);
extern int VSync(int), MoveImage(GpuRect *, int, int), ResetGraph(int);
extern int gTitleRenderState, gTitleCdActive, gTitleFrame, *gSharedState;
extern volatile u8 gScorePadType, gTitlePadType2;
extern short gTitleSequence, gTitleBankId;
extern u32 gTitleClearRow[];

void main(void) {
    int i;
    GpuRect row;
    initTitleScreen();
    stopSoundCounter(0xF2000001);
loop: /* FAKE(goto): preserve the loop entry state test */
    {
        if (gTitleRenderState) goto done;
        updateTitlePad();
        runTitleFrame();
        if (gTitleRenderState) goto done;
        if (gTitleCdActive) updateMenuPlaylist();
        gTitleFrame++;
        goto loop;
    }
done:
    switch (gScorePadType) {
    case 0x23:
        gSharedState[3] = 1;
        break;
    case 0x41:
        gSharedState[3] = 0;
        break;
    }
    switch (gTitlePadType2) {
    case 0x23:
        gSharedState[4] = 1;
        break;
    case 0x41:
        gSharedState[4] = 0;
        break;
    }
    for (i = 0; i < 24; i++) stopSoundVoice(i);
    stopSequence(gTitleSequence);
    setLoaderSpuMode(1);
    setMasterVolume(0, 0);
    setSequenceVolume(gTitleSequence, 0, 0);
    VSync(3);
    row.x = 0;
    row.y = 0;
    row.w = 640;
    row.h = 1;
    LoadImage(&row, gTitleClearRow);
    for (i = 1; i < 480; i++) {
        MoveImage(&row, 0, i);
        DrawSync(0);
    }
    stopSequence(gTitleSequence);
    closeSequence(gTitleSequence);
    SsVabClose(gTitleBankId);
    stopSoundTick();
    closeSoundDriver();
    disableCounterIrq();
    stopPadState();
#ifdef REGION_EUR
    StopCallback();
    ResetGraph(3);
#else
    ResetGraph(3);
    StopCallback();
#endif
}
