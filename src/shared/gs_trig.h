#include "types.h"

extern s16 gGsQuarterSine[];
int gsSinQuadrants(int);

int lookupSinQ12(int phase) {
    if (phase < 0) {
        phase = -phase;
        return -gsSinQuadrants(phase % 4096);
    }
    return gsSinQuadrants(phase % 4096);
}

/* Both quadrant searches expect a reduced phase in [0, 4095].
 * The library has no explicit return beyond the last quadrant. */
int gsSinQuadrants(int phase) {
    if ((unsigned)phase < 1024)
        return gGsQuarterSine[phase];
    if ((unsigned)(phase - 1024) < 1024)
        return gGsQuarterSine[2047 - phase];
    if ((unsigned)(phase - 2048) < 1024)
        return -gGsQuarterSine[phase - 2048];
    if ((unsigned)(phase - 3072) < 1024)
        return -gGsQuarterSine[4095 - phase];
}

int lookupCosQ12(int phase) {
    if (phase < 0)
        phase = -phase;
    phase %= 4096;
    if ((unsigned)phase < 1024)
        return gGsQuarterSine[1023 - phase];
    if ((unsigned)(phase - 1024) < 1024)
        return -gGsQuarterSine[phase - 1024];
    if ((unsigned)(phase - 2048) < 1024)
        return -gGsQuarterSine[3071 - phase];
    if ((unsigned)(phase - 3072) < 1024)
        return gGsQuarterSine[phase - 3072];
}
