#include "launcher.h"

void loadTimAt(u32 *file, s16 x, s16 y, s16 cx, s16 cy) {
    Tim tim;
    Rect rect;

    if (OpenTIM(file) == -1)
        biosPrintf(gTimOpenError);
    if (ReadTIM(&tim) == -1)
        biosPrintf(gTimReadError);
    if (tim.image) {
        register Rect *p __asm__("$6") = tim.pixels;
        __asm__("" : "=r"(p) : "0"(p));
        rect = *p;
        rect.x = x;
        rect.y = y;
        tim.pixels = &rect;
        LoadImage(tim.pixels, tim.image);
    }
    if (tim.colors) {
        register Rect *p __asm__("$6") = tim.palette;
        __asm__("" : "=r"(p) : "0"(p));
        rect = *p;
        rect.x = cx;
        rect.y = cy;
        tim.palette = &rect;
        LoadImage(tim.palette, tim.colors);
    }
}
