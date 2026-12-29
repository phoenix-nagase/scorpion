#include "types.h"

extern u8 gFlightPad[];
extern int gUseNegcon;
extern int gFlightButtons;
extern u8 gTwistCenters;
extern int gPreviousButtons;
extern int gPressedButtons;

extern u8 gSecondFlightPad[];
extern int gSecondUseNegcon;

void readFlightControls(void) {
    switch (gFlightPad[1]) {
    case 0x41:
        if (!gUseNegcon) {
            gFlightButtons = (gFlightPad[3] + (gFlightPad[2] << 8)) ^ 0xFFFF;
        } else {
            gFlightButtons = 0;
        }
        break;
    case 0x23:
        if (gUseNegcon) {
            gFlightButtons = (gFlightPad[3] + (gFlightPad[2] << 8)) ^ 0xFFFF;
            if (gFlightPad[7] > 184) {
                gFlightButtons |= 4;
            }
        } else {
            gFlightButtons = 0;
            __asm__(""); /* FAKE(asm): clear the mask before loading the address */
            /* Both ports store the low address byte, not the byte at that address. */
            gFlightPad[4] = (u8)(unsigned long)&gTwistCenters;
        }
        break;
    default:
        gFlightButtons = 0;
    }
    switch (gSecondFlightPad[1]) {
    case 0x41:
        if (!gSecondUseNegcon) {
            gFlightButtons |= (((u32)gSecondFlightPad[3] << 16) + ((u32)gSecondFlightPad[2] << 24)) ^ 0xFFFF0000;
        }
        break;
    case 0x23:
        if (gSecondUseNegcon) {
            gFlightButtons |= (((u32)gSecondFlightPad[3] << 16) + ((u32)gSecondFlightPad[2] << 24)) ^ 0xFFFF0000;
            if (gSecondFlightPad[7] > 184) {
                gFlightButtons |= 0x40000;
            }
        } else {
            gSecondFlightPad[4] = (u8)(unsigned long)&gTwistCenters;
        }
    }
    gPressedButtons = (gFlightButtons ^ gPreviousButtons) & gFlightButtons;
    gPreviousButtons = gFlightButtons;
}
