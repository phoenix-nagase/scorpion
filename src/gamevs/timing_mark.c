#include "vs_timing.h"

void markVsTiming(int red, int green, int blue) {
    register int r __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int g __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int b __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int count __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int period __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int pos __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int color __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register TimingBar *bar __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int start __asm__("$5"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    r = red;
    count = gVsTimeCount;
    __asm__("" : "=r"(green) : "0"(green), "r"(count)); /* FAKE(asm): preserve load and argument order */
    g = green;
    b = blue;
    if (count >= 7) return;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    count = readSoundCounter(0xF2000001);
    period = 960;
    __asm__("" : "=r"(period) : "0"(period)); /* FAKE(asm): preserve load and argument order */
    pos = count % period;
    if (pos < 0)
        pos += 3;
    count = gVsTimeStart;
    pos >>= 2;
    pos -= 100;
    if (pos < count)
        gVsTimeStart = -100;
    gVsTimeBars[gVsTimeCount].y0 = gVsTimeBars[gVsTimeCount].y2 = gVsTimeStart;
    gVsTimeBars[gVsTimeCount].y1 = gVsTimeBars[gVsTimeCount].y3 = pos;
    gVsTimeBars[gVsTimeCount].r = r;
    gVsTimeBars[gVsTimeCount].g = g;
    gVsTimeBars[gVsTimeCount].b = b;
    gVsTimeStart = pos;
    gVsTimeCount++;
}
