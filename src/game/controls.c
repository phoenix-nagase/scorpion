#include "types.h"

extern u8 gFlightPad[];
extern int gUseNegcon;
extern int gFlightButtons;
extern u8 gTwistCenter;
extern int gPreviousButtons;
extern int gPressedButtons;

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
            gFlightPad[4] = gTwistCenter;
        }
        break;
    default:
        gFlightButtons = 0;
    }
    gPressedButtons = (gFlightButtons ^ gPreviousButtons) & gFlightButtons;
    gPreviousButtons = gFlightButtons;
}
