#include "gpu.h"

extern int gGpuReverse;

int getDisplayStart(GpuRect *arg) {
    /* FAKE(asm): keep the rectangle in the incoming argument register. */
    register GpuRect *rect __asm__("$4") = arg;
    __asm__("" : "=r"(rect) : "0"(rect));
    switch (gGpuType) {
    case 1:
        if (gGpuReverse)
            return 1024 - rect->x - rect->w;
    case 0:
        return rect->x;
    case 2:
        if (gGpuReverse) {
            int w = rect->w / 2;
            int x = rect->x;
            int value;
            __asm__("" : : "r"(w), "r"(x)); /* FAKE(asm): finish the signed division first */
            value = 1024 - w;
            __asm__("" : : "r"(value)); /* FAKE(asm): preserve subtraction order */
            return value - x;
        }
        {
            /* FAKE(asm): reproduce signed x / 2 with the original register pairing. */
            register unsigned raw __asm__("$2") = (unsigned)(u16)rect->x << 16;
            register int x __asm__("$3");
            __asm__("" : "=r"(raw) : "0"(raw));
            x = (int)raw >> 16;
            __asm__("" : : "r"(x)); /* FAKE(asm): retain the signed intermediate in v1 */
            x += raw >> 31;
            __asm__("" : : "r"(x)); /* FAKE(asm): retain the signed intermediate in v1 */
            return x >> 1;
        }
    }
    /* Other GPU types have no defined result in the original. */
}
