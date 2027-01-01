#include "frame_timing.h"
#include "types.h"

extern void DrawSync(int);
extern void VSync(int);
extern void drawDebugText(s32, int, void *);
extern void drawTextBuffer(void);
extern void queueMissionScene(void);
extern void updateFlightCamera(void);
extern void drawPlayerModel(void);
extern s32 gsActiveBuffer(void);
extern void gsDrawOT(void *);
extern void gsSetWorkBase(void *);
extern void gsSwapBuffers(void);
extern void readFlightControls(void);
extern s32 readSoundCounter(s32);
extern void stopSoundCounter(int);
extern void updateDebugButtons(void);
extern void updateDiscTrack(void);
extern s32 gPauseDelay;
#ifdef REGION_JPN
extern s32 gPressedButtons, gCaptionsDisabled, gCueTimer;
extern u8 gCaptionOnLabel, gCaptionOffLabel;
#endif
extern u8 D_8008CD50;
extern u8 D_8008CD54;
extern u8 D_8008CD58;
extern u8 D_8008CD5C;
extern u8 D_8008CD60;
extern s32 gPauseTime;
extern u8 D_8009F240;
extern u8 D_8009F26C;
extern u8 gFlightPackets[2][0x20000];
extern void *gSceneTable;
extern void *gAimTable;
extern void *gGlyphOrderTable;
extern s32 gTextBufferIndex;
extern unsigned char gTextOrderTables;
extern s32 gTextTableIndex;
extern s32 gViewMode;

void drawPauseFrame(void) {
    s32 offset;
    s32 buffer;
    s32 timeLeft;

    s32 stride;
    s32 elapsed;
    s32 spacing;

    buffer = gsActiveBuffer();
    gTextTableIndex = buffer;
    gsSetWorkBase(gFlightPackets[buffer]);
    stride = gTextTableIndex * 0x14;
    gAimTable = stride + &gTextOrderTables;
    gSceneTable = stride + &D_8009F240;
    gGlyphOrderTable = stride + &D_8009F26C;
    updateDiscTrack();
    updateFlightCamera();
    queueMissionScene();
    gTextBufferIndex = gTextTableIndex;
#ifdef REGION_JPN
    if ((gPressedButtons & 4) || (gPressedButtons & 8)) {
        gPauseDelay = 18;
        gCaptionsDisabled ^= 1;
        if (gCaptionsDisabled)
            gCueTimer = 1;
    }
#endif
    timeLeft = gPauseDelay - 1;
    gPauseDelay = timeLeft;
#ifdef REGION_JPN
    if (timeLeft > 0) {
        if (gCaptionsDisabled) drawDebugText(120, 140, &gCaptionOffLabel);
        else drawDebugText(120, 140, &gCaptionOnLabel);
    } else {
#else
    if (timeLeft <= 0) {
#endif
        gPauseDelay = 0;
    }
    elapsed = gPauseTime + 1;
    gPauseTime = elapsed;
    __asm__("" : "=r"(elapsed) : "0"(elapsed)); /* FAKE(asm): compare after storing the counter */
    if (elapsed > 0xFFFF) {
        gPauseTime = 0x7F;
    }
    if ((gPauseTime < 0x20) || ((gPauseTime & 0xF) < 0xC)) {
        if (gPauseTime < 0x1E) {
            spacing = 0x1E - gPauseTime;
        } else {
            spacing = 0;
        }
        offset = spacing * 2;
        drawDebugText(0x8C - offset, 0x6E, &D_8008CD50);
        drawDebugText(0x94 - spacing, 0x6E, &D_8008CD54);
        drawDebugText(0x9C, 0x6E, &D_8008CD58);
        drawDebugText(spacing + 0xA4, 0x6E, &D_8008CD5C);
        drawDebugText(offset + 0xAC, 0x6E, &D_8008CD60);
    }
    updateDebugButtons();
    drawTextBuffer();
    if (gViewMode == 1) {
        drawPlayerModel();
    }
    DrawSync(0);
    spacing = readSoundCounter(0xF2000001);
    if (spacing < FRAME_EARLY) {
loop_14:
        if (readSoundCounter(0xF2000001) < FRAME_WAIT) {
            goto loop_14; /* FAKE(goto): poll the counter until the next frame. */
        }
        goto block_17; /* FAKE(goto): join the vertical sync path. */
    }
    if ((u32) (spacing - FRAME_WINDOW) >= 0x5BU) {
block_17:
        VSync(0);
    }
    readFlightControls();
    stopSoundCounter(0xF2000001);
    gsSwapBuffers();
    gsDrawOT((gTextTableIndex * 0x14) + &D_8009F240);
    gsDrawOT((gTextTableIndex * 0x14) + &gTextOrderTables);
    gsDrawOT((gTextTableIndex * 0x14) + &D_8009F26C);
}
