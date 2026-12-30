#include "vs_timing.h"

void initVsTiming(void) {
    register int i __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register TimingBar *bar __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register TimingBar *base __asm__("$21"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    i = 0;
    base = gVsTimeBars;
    for (; i < 8; i++) {
        offset = i * 24;
        bar = (TimingBar *)(offset + (int)base);
        SetPolyF4(bar);
        SetShadeTex(bar, 0);
        gVsTimeBars[i].x0 = 72;
        gVsTimeBars[i].x1 = 72;
        gVsTimeBars[i].x2 = 75;
        gVsTimeBars[i].x3 = 75;
        __asm__("" : "=r"(i) : "0"(i) : "memory"); /* FAKE(asm): reload object fields */
    }
    for (i = 0; i < 4; i++) {
        register int index __asm__("$3") = i * 3; /* FAKE(asm): preserve register allocation */
        register int value __asm__("$2") = ((u8 *)gVsTimeColors)[index]; /* FAKE(asm): preserve register allocation */
        register int loc __asm__("$4") = i << 4; /* FAKE(asm): preserve register allocation */
        gVsTimeLines[i].attr = 0;
        gVsTimeLines[i].r = value;
        gVsTimeLines[i].g = ((u8 *)gVsTimeColors)[index + 1];
        gVsTimeLines[i].b = ((u8 *)gVsTimeColors)[index + 2];
        gVsTimeLines[i].x0 = 66;
        gVsTimeLines[i].x1 = 80;
        value = ((loc - i) << 2) - 100;
        gVsTimeLines[i].y0 = value;
        gVsTimeLines[i].y1 = value;
        __asm__("" : "=r"(i) : "0"(i) : "memory"); /* FAKE(asm): reload object fields */
    }
}
