#include "types.h"

typedef struct { int x, y; } HudPoint;
typedef struct { int attribute; s16 x0, y0, x1, y1; u8 r, g, b, pad; } HudLine;
typedef struct { HudPoint start, end; } HudSegment;

extern HudLine gAimLines[];
extern HudSegment gAimSegments[];
extern int gAimAlert;
extern int gAimOffsetX, gAimOffsetY;
extern void *gAimTable;
extern void GsSortLine(HudLine *, void *, int);

void drawAimRing(void) {
    int i;
    register u16 value __asm__("$2"); /* FAKE(asm): preserve the sprite coordinate register */
    register u16 x __asm__("$5"); /* FAKE(asm): preserve offset register */
    register u16 y __asm__("$4"); /* FAKE(asm): preserve offset register */
    void *table;
    register int depth __asm__("$6"); /* FAKE(asm): keep depth in the third argument register */
    for (i = 0; i < 32; i++) {
        if (gAimAlert) {
            gAimLines[i].r = 255;
            gAimLines[i].g = 0;
            gAimLines[i].b = 0;
        } else {
            gAimLines[i].r = 255;
            gAimLines[i].g = 255;
            gAimLines[i].b = 255;
        }
        value = gAimSegments[i].start.x;
        x = gAimOffsetX;
        y = gAimOffsetY;
        gAimLines[i].x0 = value + x;
        value = gAimSegments[i].start.y;
        value += y;
        gAimLines[i].y0 = value;
        value = gAimSegments[i].end.x;
        value += x;
        gAimLines[i].x1 = value;
        value = gAimSegments[i].end.y;
        table = gAimTable;
        depth = 1;
        __asm__("" : : "r"(depth)); /* FAKE(asm): keep depth before the last coordinate */
        gAimLines[i].y1 = value + y;
        GsSortLine(&gAimLines[i], table, depth);
    }
}
