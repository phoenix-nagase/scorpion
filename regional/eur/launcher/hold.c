#include "launcher.h"

extern int gHold;

int holdScreen(int frames) {
    if (gHold == 0)
        gHold = frames;
    return !--gHold;
}
