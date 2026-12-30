#include "gpu.h"

typedef struct {
    int input, output, ready;
    GpuRect buffers[2], slice;
} MovieState;
extern MovieState gMovieDisplay;
extern int gStreamPending;
extern u32 *gMovieInputs[];
u32 *gMovieOutput;
u8 gMoviePosition, gMovieSeconds, gMovieSector;
int gMovieFrameLimit, gMovieStatus;
extern void initMovieStream(int), stopMovieStream(void), startMovieStream(void), waitMovieFrame(void);
extern int nextMovieFrame(void), readMoviePad(int);
extern void DecDCTin(u32 *, int), DecDCTout(u32 *, int), DecDCTReset(int);
extern void cdStreamReady(void);
extern int VSync(int);
extern GpuDisplayEnv *SetDefDispEnv(GpuDisplayEnv *, int, int, int, int);
extern GpuDrawEnv *SetDefDrawEnv(GpuDrawEnv *, int, int, int, int);

#define FRONT gMovieDisplay.buffers[!gMovieDisplay.output]
#define BACK gMovieDisplay.buffers[gMovieDisplay.output]

int playMovie(u8 *pos, int frames, int repeat, int mask) {
    GpuDisplayEnv disp;
    GpuDrawEnv draw;
    int status = 0;
    int pad[2]; /* FAKE(pad): retain frame size */
    register int end __asm__("$18") = frames - 10; /* FAKE(asm): preserve register allocation */
    register int wide __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int column __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int quotient __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int height __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int rows __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int tall __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int blocks __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register u32 *out __asm__("$4"); /* FAKE(asm): preserve register allocation */

    gMoviePosition = pos[0];
    gMovieSeconds = pos[1];
    gMovieSector = pos[2];
    gMovieFrameLimit = end;
    initMovieStream(-1);
    if (nextMovieFrame() < 0) {
        stopMovieStream();
        return -1;
    }
again:
    __asm__ volatile("" : : : "memory", "$16", "$19"); /* FAKE(asm): reload object fields */
    for (;;) {
        DecDCTin(gMovieInputs[gMovieDisplay.input], 3);
        column = gMovieDisplay.slice.w - 1;
        quotient = column / 24;
        wide = quotient + 1;
        height = gMovieDisplay.slice.h;
        out = gMovieOutput;
        rows = height - 1;
        tall = rows / 16 + 1;
        blocks = tall * 384;
        DecDCTout(out, (wide * blocks) >> 1);
        if (nextMovieFrame() < 0) {
            status = -1;
            break;
        }
        waitMovieFrame();
        if (gStreamPending) {
            cdStreamReady();
            gStreamPending = 0;
        }
        DrawSync(0);
        DecDCTReset(1);
        VSync(0);
        SetDefDispEnv(&disp, FRONT.x, FRONT.y, FRONT.w, FRONT.h);
        SetDefDrawEnv(&draw, BACK.x, BACK.y, BACK.w, BACK.h);
        disp.display.w = disp.display.w * 2 / 3;
        disp.rgb24 = 1;
        disp.screen.x = -1;
        PutDispEnv(&disp);
        PutDrawEnv(&draw);
        SetDispMask(1);
        if (mask) {
            status = readMoviePad(1);
            if (status & mask)
                break;
        }
        if (gMovieFrameLimit != 0)
            goto again; /* FAKE(goto): retain shared dispatch tails. */
        else {
            if (!repeat)
                break;
            if (repeat == 1) {
                gMovieFrameLimit = end;
                startMovieStream();
                gMovieStatus = 0;
            }
        }
    }
    stopMovieStream();
    return status;
}
