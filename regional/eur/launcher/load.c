#include "launcher.h"

void loadTims(u32 **files, u16 count) {
    u16 i;
    Tim tim;
    for (i = 0; i < count; ++i, ++files) {
        if (OpenTIM(*files) == -1)
            biosPrintf(gTimOpenError);
        if (ReadTIM(&tim) == -1)
            biosPrintf(gTimReadError);
        if (tim.image)
            LoadImage(tim.pixels, tim.image);
        if (tim.colors)
            LoadImage(tim.palette, tim.colors);
    }
}
