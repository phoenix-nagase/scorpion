#include "types.h"

typedef struct {
    int *vertices;
    int vertexCount;
    int *normals;
    int normalCount;
    u8 *primitives;
    u32 count;
    int scale;
} GsLinkedModel;

extern char gGsInvalidPrimitive[];
void bootPrintf(const char *, ...);

void GsLinkObject4(GsLinkedModel *base, GsLinkedModel **obj, int index) {
    int pad[2]; /* FAKE(pad): preserve object linker frame */
    u8 mode = 0, previous;
    u32 i = 0, run = 0;
    u8 *p;
    register u8 *first __asm__("$20"); /* FAKE(asm): keep first packet in s4 */
    u32 n;

    obj[2] = base += index;
    p = base->primitives;
    n = base->count;
    first = p;
    if (n) {
    next:
        previous = mode;
        mode = p[3];
        if (previous && mode != previous) {
            *(u16 *)first = run;
            run = 0;
            first = p;
        }
        switch (mode & 0xFD) {
        case 0x28:
        case 0x30:
            p += 20;
            break;
        case 0x20:
        case 0x21:
        case 0x29:
            p += 16;
            break;
        case 0x25:
        case 0x34:
        case 0x39:
            p += 28;
            break;
        case 0x2C:
        case 0x2D:
            p += 32;
            break;
        case 0x3D:
            p += 44;
            break;
        case 0x35:
        case 0x3C:
            p += 36;
            break;
        case 0x24:
        case 0x31:
        case 0x38:
            p += 24;
            break;
        default:
            bootPrintf(gGsInvalidPrimitive, mode);
        }
        i++;
        run++;
        if (i < n)
            goto next; /* FAKE(goto): keep jump table lookup in the loop */
    }
    *(u16 *)first = run;
}
