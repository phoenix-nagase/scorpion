#include "types.h"

extern int gCueDisabled, gFlightButtons, gPressedButtons;
extern u16 gSecondFlightButtons, gSecondPressedButtons;
extern char gPlayerFlights[];
extern void startGunBurst(void *), launchMissile(void *), toggleViewTarget(void *);
extern int gGunButton, gMissileButton, gViewButton;

int readFlightEndingInput(int slot) {
    /* FAKE(asm): preserve the original register allocation */
    register int held __asm__("$3");
    register int value __asm__("$2");
    register int player __asm__("$16");
    register int pressed __asm__("$17");
    register int offset __asm__("$4");

    held = gCueDisabled;
    value = 1;
    player = slot;
    if (held == value) return 0;
    if (player) {
        held = gSecondFlightButtons;
        pressed = gSecondPressedButtons;
    } else {
        held = gFlightButtons;
        pressed = gPressedButtons;
    }
    value = gGunButton;
    if (held & value) {
        offset = player * 3;
        value = offset << 3;
        offset += value;
        offset <<= 4;
        value = (int)gPlayerFlights;
        startGunBurst((void *)(offset + value));
    }
    value = gMissileButton;
    if (pressed & value) {
        offset = player * 3;
        value = offset << 3;
        offset += value;
        offset <<= 4;
        value = (int)gPlayerFlights;
        launchMissile((void *)(offset + value));
    }
    value = gViewButton;
    if (pressed & value) {
        offset = player * 3;
        value = offset << 3;
        offset += value;
        offset <<= 4;
        value = (int)gPlayerFlights;
        toggleViewTarget((void *)(offset + value));
    }
    return 0;
}
