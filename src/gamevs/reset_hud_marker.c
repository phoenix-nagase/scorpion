#include "types.h"

extern int gHudMarker, gHudMarkerPos[];

void resetHudMarker(int *state) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");

    gHudMarker = 0;
    value = state[2];
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp = 40;
    gHudMarkerPos[value] = temp;
}
