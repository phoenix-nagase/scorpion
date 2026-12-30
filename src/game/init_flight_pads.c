#include "types.h"

extern int gPressedButtons, gPreviousButtons, gFlightButtons;
extern u8 gFlightPad[], gSecondFlightPad[];
extern void biosInitFlightPads(u8 *, int, u8 *, int), biosStartFlightPads(void), ChangeClearPAD(int);

void initFlightPads(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$3");
    register int fill __asm__("$4");
    register int size __asm__("$5");

    gPressedButtons = 0;
    gPreviousButtons = 0;
    gFlightButtons = 0;
    i = 0;
    fill = 255;
    do {
        gFlightPad[i] = fill;
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        i++;
    } while (i < 16);
    i = 0;
    fill = 255;
    do {
        gSecondFlightPad[i] = fill;
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        i++;
    } while (i < 16);
    size = 16;
    __asm__("" : "=r"(size) : "0"(size)); /* FAKE(asm): preserve load and argument order */
    biosInitFlightPads(gFlightPad, size, gSecondFlightPad, 16);
    biosStartFlightPads();
    ChangeClearPAD(0);
}
