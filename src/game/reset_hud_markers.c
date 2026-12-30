#include "types.h"

extern int gHudMarkers[], gHudMarkerCount;

void resetHudMarkers(void) {
    gHudMarkers[0] = 0;
    gHudMarkerCount = 40;
}
