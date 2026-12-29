#include "types.h"

extern void setMasterVolume(s32, s32);
extern s32 gFlightVolume;

void fadeFlightVolume(void) {
    s32 volume;

    volume = gFlightVolume - 1;
    gFlightVolume = volume;
    if (volume < 0) {
        gFlightVolume = 0;
    }
    setMasterVolume(gFlightVolume, gFlightVolume);
}
