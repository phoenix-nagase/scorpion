#include "types.h"

extern int gCueDisabled, gFlightButtons, gPressedButtons;
extern u16 gSecondFlightButtons, gSecondPressedButtons;
extern char gPlayerFlights[];
extern void startGunBurst(void *), launchMissile(void *), toggleViewTarget(void *);
typedef struct { int gun, missile, view; int other[11]; } FlightBinding;
extern FlightBinding gFlightBindings[];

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
    value = gFlightBindings[player].gun;
    if (held & value) {
        offset = (player << 4) - player;
        offset = ((offset << 3) + player) << 3;
        value = (int)gPlayerFlights;
        startGunBurst((void *)(offset + value));
    }
    value = gFlightBindings[player].missile;
    if (pressed & value) {
        offset = (player << 4) - player;
        offset = ((offset << 3) + player) << 3;
        value = (int)gPlayerFlights;
        launchMissile((void *)(offset + value));
    }
    value = gFlightBindings[player].view;
    if (pressed & value) {
        offset = (player << 4) - player;
        offset = ((offset << 3) + player) << 3;
        value = (int)gPlayerFlights;
        toggleViewTarget((void *)(offset + value));
    }
    return 0;
}
