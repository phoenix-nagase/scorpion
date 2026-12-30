#include "gpu.h"

extern int gDebugFontCount, gDebugFontDefault;
int printDebugFont(int, ...);

void setDebugFont(int id) {
    if (id < 0 || id > gDebugFontCount)
        return;
    gDebugFontDefault = id;
    gGpuPrintf = (int (*)(const char *, ...))printDebugFont;
}
