#include "types.h"

extern u16 gFlightButtons, gSecondFlightButtons;
extern u16 gPressedButtons, gSecondPressedButtons;
extern u16 gDebugHeld[2], gDebugPressed[2], gDebugPad[2];

void copyDebugButtons(void) {
    /* FAKE(asm): preserve the original register allocation */
    register u16 first __asm__("$5") = gFlightButtons;
    register u16 second __asm__("$4") = gSecondFlightButtons;
    register u16 *out __asm__("$2");
    register u16 *pressed __asm__("$3");
    register int value __asm__("$2");

    out = gDebugHeld;
    __asm__("" : "=r"(out) : "0"(out)); /* FAKE(asm): preserve load and argument order */
    out[0] = first;
    out[1] = second;
    value = gPressedButtons;
    pressed = gDebugPressed;
    __asm__("" : "=r"(pressed) : "0"(pressed)); /* FAKE(asm): preserve load and argument order */
    pressed[0] = value;
    pressed[1] = gSecondPressedButtons;
    out = gDebugPad;
    __asm__("" : "=r"(out) : "0"(out)); /* FAKE(asm): preserve load and argument order */
    out[0] = first;
    out[1] = second;
}
