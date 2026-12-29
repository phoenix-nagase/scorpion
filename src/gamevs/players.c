#include "types.h"

extern int gVersusFlags;
extern int gVersusSelections[2];

void initVersusSelections(void) {
    if (gVersusFlags & 1) {
        gVersusSelections[0] = 17;
        gVersusSelections[1] = 18;
    } else {
        gVersusSelections[0] = 1;
        gVersusSelections[1] = 2;
    }
}
