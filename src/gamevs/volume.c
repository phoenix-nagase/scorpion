#include "types.h"

extern void setMasterVolume(int, int);

void muteFlight(void) {
    setMasterVolume(0, 0);
}

void restoreFlightVolume(void) {
    setMasterVolume(0x7F, 0x7F);
}
