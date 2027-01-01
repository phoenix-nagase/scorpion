#include "frame_timing.h"
#include "types.h"

extern void DrawSync(int);
extern void VSync(int);
extern void gsSetViewClip(s16 *);
extern void gsDrawOT(void *);
extern void gsSwapBuffers(void);
extern void readFlightControls(void);
extern s32 readSoundCounter(s32);
extern void stopSoundCounter(int);
extern s32 gWarningTimer;
extern u8 D_8009F240;
extern u8 D_8009F26C;
extern unsigned char gTextOrderTables;
extern s32 gTextTableIndex;
extern s32 gTrailFrame;

void presentMissionFrame(void) {
    s16 bounds[4];
    s16 var_v0;
    s32 buffer;

    int frame;
    DrawSync(0);
    buffer = readSoundCounter(0xF2000001);
    if (buffer < FRAME_EARLY) {
loop_2:
        if (readSoundCounter(0xF2000001) < FRAME_WAIT) {
            goto loop_2; /* FAKE(goto): wait for frame counter */
        }
        goto block_5; /* FAKE(goto): share vertical sync */
    }
    if ((u32) (buffer - FRAME_WINDOW) >= 0x5BU) {
block_5:
        VSync(0);
    }
    readFlightControls();
    stopSoundCounter(0xF2000001);
    gsSwapBuffers();
    frame = gTrailFrame;
    if (frame < 0x10) {
        if (frame != 0xF) {
            bounds[0] = 0xA0 - (frame * 0xA);
            bounds[2] = (frame * 3 << 3) - frame * 3;
            bounds[1] = 0x78 - (frame * 8);
            var_v0 = frame * 0x10;
        } else {
            bounds[0] = 0;
            bounds[1] = 0;
            bounds[2] = 0x140;
            var_v0 = 0xF0;
        }
        bounds[3] = var_v0;
        gsSetViewClip(&bounds[0]);
    }
    gsDrawOT((gTextTableIndex * 0x14) + &D_8009F240);
    gsDrawOT((gTextTableIndex * 0x14) + &gTextOrderTables);
    gsDrawOT((gTextTableIndex * 0x14) + &D_8009F26C);
    gTrailFrame += 1;
    gWarningTimer -= 1;
}
