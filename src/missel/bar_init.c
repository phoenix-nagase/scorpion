#include "scene.h"
#include "types.h"
typedef struct {
    int attr;
    short x, y, w, h;
    u8 r, g, b, pad;
} Bar;
extern Bar gSelectionTimingBars[], gSelectionTimingTicks[], gSelectionTimingTotal;

void initSelectionTimingBars(void) {
    unsigned i;
    for (i = 0; i < 5; i++) {
        gSelectionTimingBars[i].attr = 0x40000000;
        gSelectionTimingBars[i].x = -288;
        gSelectionTimingBars[i].y = 168;
        gSelectionTimingBars[i].h = 6;
    }
    gSelectionTimingBars[0].r = 224;
    gSelectionTimingBars[0].g = 224;
    gSelectionTimingBars[0].b = 16;
    gSelectionTimingBars[1].r = 224;
    gSelectionTimingBars[1].g = 224;
    gSelectionTimingBars[1].b = 224;
    gSelectionTimingBars[2].r = 16;
    gSelectionTimingBars[2].g = 16;
    gSelectionTimingBars[2].b = 255;
    gSelectionTimingBars[3].r = 16;
    gSelectionTimingBars[3].g = 255;
    gSelectionTimingBars[3].b = 16;
    gSelectionTimingBars[4].r = 255;
    gSelectionTimingBars[4].g = 16;
    gSelectionTimingBars[4].b = 16;
    gSelectionTimingTotal.attr = 0x40000000;
    gSelectionTimingTotal.r = 111;
    gSelectionTimingTotal.g = 255;
    gSelectionTimingTotal.b = 111;
    gSelectionTimingTotal.x = -288;
    gSelectionTimingTotal.y = 176;
    gSelectionTimingTotal.h = 6;
    for (i = 0; i < 10; i++) {
        gSelectionTimingTicks[i].attr = 0x40000000;
        gSelectionTimingTicks[i].r = 255;
        gSelectionTimingTicks[i].g = 255;
        gSelectionTimingTicks[i].b = 255;
    }
    gSelectionTimingTicks[7].r = 255;
    gSelectionTimingTicks[7].g = 112;
    gSelectionTimingTicks[7].b = 112;
    gSelectionTimingTicks[0].x = -288;
    gSelectionTimingTicks[0].y = 162;
    gSelectionTimingTicks[0].w = 240;
    gSelectionTimingTicks[0].h = 2;
    {
        register int left __asm__("$9") = 0xFEC0; /* FAKE(asm): retain screen midpoint */
        __asm__("" : "=r"(left) : "0"(left)); /* FAKE(asm): preserve the separate midpoint add */
        i = 1;
        {
            register int y __asm__("$8") = 164; /* FAKE(asm): hold the tick row */
            register int w __asm__("$7") = 2; /* FAKE(asm): hold the tick width */
            register int h __asm__("$6") = 24; /* FAKE(asm): hold the tick height */
            register int x __asm__("$4") = 32; /* FAKE(asm): keep the tick position in a0 */
            for (; i < 10; i++) {
                gSelectionTimingTicks[i].x = x + left;
                gSelectionTimingTicks[i].y = y;
                gSelectionTimingTicks[i].w = w;
                gSelectionTimingTicks[i].h = h;
                x += 40;
                __asm__("" : : "r"(i)); /* FAKE(asm): retain the tick index */
            }
        }
    }
}
