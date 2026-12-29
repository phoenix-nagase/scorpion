#include "types.h"

typedef struct { int x, y; } HudPoint;
typedef struct { int attribute; s16 x0, y0, x1, y1; u8 r, g, b, pad; } HudLine;
typedef struct { HudPoint start, end; } HudSegment;

extern HudLine gAimLines[];
extern HudSegment gAimSegments[];
extern int lookupCosQ12(int);
extern int lookupSinQ12(int);

void initAimRing(void) {
    int i, angle;
    register int raw __asm__("$2"); /* FAKE(asm): keep the trigonometric result live through the store */
    register int value __asm__("$3"); /* FAKE(asm): keep ring coordinate products in the same register */
    for (i = 0; i < 32; i++) {
        gAimLines[i].attribute = 0x40000000;
        gAimLines[i].r = 255;
        gAimLines[i].g = 255;
        gAimLines[i].b = 255;
    }
    /* Scale Q12 coordinates to a 80-pixel radius. */
    for (i = 0, angle = 0; i < 32; i++, angle += 128) {
        raw = lookupCosQ12(angle);
        value = (int)((unsigned)raw << 2) + raw;
        value *= 16;
        value /= 4096;
        gAimSegments[i].start.x = value;
        __asm__("" : : "r"(raw)); /* FAKE(asm): preserve the offset register */
        raw = lookupSinQ12(angle);
        value = (int)((unsigned)raw << 2) + raw;
        value *= 16;
        value /= 4096;
        gAimSegments[i].start.y = value;
        __asm__("" : : "r"(raw)); /* FAKE(asm): preserve the offset register */
        raw = lookupCosQ12(angle + 127);
        value = (int)((unsigned)raw << 2) + raw;
        value *= 16;
        value /= 4096;
        gAimSegments[i].end.x = value;
        __asm__("" : : "r"(raw)); /* FAKE(asm): preserve the offset register */
        raw = lookupSinQ12(angle + 127);
        value = (int)((unsigned)raw << 2) + raw;
        value *= 16;
        value /= 4096;
        gAimSegments[i].end.y = value;
        __asm__("" : : "r"(raw)); /* FAKE(asm): preserve the offset register */
    }
}
