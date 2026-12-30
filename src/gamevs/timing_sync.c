#include "vs_timing.h"

void syncVsTiming(void) {
    register int count __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int period __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int pos __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int color __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register TimingBar *bar __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int start __asm__("$5"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    count = readSoundCounter(0xF2000001);
    period = 960;
    __asm__("" : "=r"(period) : "0"(period)); /* FAKE(asm): preserve load and argument order */
    pos = count % period;
    if (pos < 0)
        pos += 3;
    count = readSoundCounter(0xF2000001);
    period = 240;
    __asm__("" : "=r"(period) : "0"(period)); /* FAKE(asm): preserve load and argument order */
    color = count / period;
    __asm__("" : "=r"(pos) : "0"(pos), "r"(color) : "$4"); /* FAKE(asm): preserve load and argument order */
    pos >>= 2;
    pos -= 100;
    bar = (TimingBar *)&gVsTimeBars[7].x0;
    __asm__("" : "=r"(bar) : "0"(bar)); /* FAKE(asm): preserve load and argument order */
    ((TimingBar *)((char *)bar - 8))->x0 = 67;
    __asm__ volatile("" : : : "memory", "$5"); /* FAKE(asm): reload object fields */
    start = -100;
    ((TimingBar *)((char *)bar - 8))->y0 = start;
    ((TimingBar *)((char *)bar - 8))->x1 = 67;
    ((TimingBar *)((char *)bar - 8))->y1 = pos;
    __asm__ volatile("" : "=r"(color) : "0"(color) : "memory", "$3"); /* FAKE(asm): reload object fields */
    ((TimingBar *)((char *)bar - 8))->x2 = 70;
    ((TimingBar *)((char *)bar - 8))->y2 = start;
    ((TimingBar *)((char *)bar - 8))->x3 = 70;
    ((TimingBar *)((char *)bar - 8))->y3 = pos;
    __asm__ volatile("" : "=r"(color) : "0"(color) : "memory"); /* FAKE(asm): reload object fields */
    ((TimingBar *)((char *)bar - 8))->r = gVsTimeColors[color][0];
    ((TimingBar *)((char *)bar - 8))->g = gVsTimeColors[color][1];
    ((TimingBar *)((char *)bar - 8))->b = gVsTimeColors[color][2];
    DrawSyncCallback(0);
}
