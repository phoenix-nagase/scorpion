#include "vs_timing.h"

void finishVsTiming(void) {
    register int count __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int period __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int pos __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int color __asm__("$5"); /* FAKE(asm): preserve register allocation */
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
    __asm__("" : "=r"(pos) : "0"(pos), "r"(color)); /* FAKE(asm): preserve load and argument order */
    count = gVsTimeStart;
    pos >>= 2;
    pos -= 100;
    if (pos < count)
        gVsTimeStart = -100;
    {
        register int begin __asm__("$4") = (unsigned short)gVsTimeStart; /* FAKE(asm): preserve register allocation */
        gVsTimeBars[gVsTimeCount].y0 = gVsTimeBars[gVsTimeCount].y2 = begin;
    }
    {
        register int end __asm__("$4"); /* FAKE(asm): preserve register allocation */

        end = pos;
        __asm__("" : "=r"(end) : "0"(end)); /* FAKE(asm): preserve load and argument order */
        gVsTimeBars[gVsTimeCount].y1 = gVsTimeBars[gVsTimeCount].y3 = end;
    }
    gVsTimeBars[gVsTimeCount].r = gVsTimeColors[color][0];
    gVsTimeBars[gVsTimeCount].g = gVsTimeColors[color][1];
    gVsTimeBars[gVsTimeCount].b = gVsTimeColors[color][2];
    gVsTimeCount++;
}
