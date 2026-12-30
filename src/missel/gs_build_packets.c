#include "vectors.h"
#include "types.h"

extern char gGsInvalidPacketMode[];
void bootPrintf(const char *, ...);

/* Advance past the screen coordinates that projection will fill later.
 * Each primitive has two packet copies, one for each display buffer. */
#define PUT(value, step) { *q = (value); q += (step); }
#define GRAY 0x808080
#define NEUTRAL ((p[0] & 0xFF000000) | GRAY)
#define TINT(word) ((p[0] & 0xFE000000) | p[word])

#define FLAT3() PUT(p[1], 4)
#define FLAT4() PUT(p[1], 5)
#define SMOOTH3(a, b, c) PUT(p[a], 2); PUT(p[b], 2); PUT(p[c], 2)
#define SMOOTH4(a, b, c, d) SMOOTH3(a, b, c); PUT(p[d], 2)
#define TEX3(color) PUT(color, 2); PUT(p[1], 2); PUT(p[2], 2); PUT(p[3], 1)
#define TEX4(color) PUT(color, 2); PUT(p[1], 2); PUT(p[2], 2); PUT(p[3], 2); PUT(p[4], 1)
#define SHADE3(a, b, c) PUT(a, 2); PUT(p[1], 1); PUT(b, 2); PUT(p[2], 1); PUT(c, 2); PUT(p[3], 1)
#define SHADE4(a, b, c, d) SHADE3(a, b, c); PUT(d, 2); PUT(p[4], 1)
#define DOUBLE_PACKET(words, emit) { emit; q++; emit; p += (words); }

void *gsBuildModelPackets(MissionModel *model, void *arena) {
    u8 mode = 0, previous;
    u32 *q = arena;
    register u32 *header __asm__("$20") = q; /* FAKE(asm): retain the run header in s4 */
    u32 *record = (u32 *)model->words[2];
    u32 *p = (u32 *)record[4];
    u32 count = record[5];
    u32 i, run;
    register void *result __asm__("$2"); /* FAKE(asm): return the cursor in v0 */
    register u32 final __asm__("$3"); /* FAKE(asm): assemble the terminal tag in v1 */

    __asm__("" : "=r"(header) : "0"(header)); /* FAKE(asm): preserve the original packet pointer */
    model->words[3] = (u32)q;
    __asm__("" : : "r"(q) : "memory"); /* FAKE(asm): store the packet base before advancing */
    q += 2;
    for (i = 0, run = 0; i < count; i++, run++) {
        previous = mode;
        mode = *(volatile u8 *)((int)p + 3); /* FAKE(expr): read the mode via the primitive header */
        /* Consecutive primitives with the same mode share a DMA header. */
        if (previous && mode != previous) {
            register u32 addr __asm__("$3") = 0xFFFFFF; /* FAKE(asm): keep the packet address mask in v1 */
            header[1] = run;
            run = 0;
            header[0] = ((u32)previous << 24) | ((u32)q & addr);
            header = q;
            q += 2;
        }
        q++;
        switch (mode & 0xFD) {
        case 0x20:
        case 0x21:
            DOUBLE_PACKET(4, FLAT3());
            break;
        case 0x24:
            DOUBLE_PACKET(6, TEX3(NEUTRAL));
            break;
        case 0x30:
            DOUBLE_PACKET(5, SMOOTH3(1, 1, 1));
            break;
        case 0x34:
            DOUBLE_PACKET(7, SHADE3(NEUTRAL, GRAY, GRAY));
            break;
        case 0x28:
            DOUBLE_PACKET(5, FLAT4());
            break;
        case 0x29:
            DOUBLE_PACKET(4, FLAT4());
            break;
        case 0x2C:
            DOUBLE_PACKET(8, TEX4(NEUTRAL));
            break;
        case 0x38:
            DOUBLE_PACKET(6, SMOOTH4(1, 1, 1, 1));
            break;
        case 0x3C:
            DOUBLE_PACKET(9, SHADE4(NEUTRAL, GRAY, GRAY, GRAY));
            break;
        case 0x31:
            DOUBLE_PACKET(6, SMOOTH3(1, 2, 3));
            break;
        case 0x25:
            DOUBLE_PACKET(7, TEX3(TINT(4)));
            break;
        case 0x35:
            DOUBLE_PACKET(9, SHADE3(TINT(4), p[5], p[6]));
            break;
        case 0x39:
            DOUBLE_PACKET(7, SMOOTH4(1, 2, 3, 4));
            break;
        case 0x2D:
            DOUBLE_PACKET(8, TEX4(TINT(5)));
            break;
        case 0x3D:
            DOUBLE_PACKET(11, SHADE4(TINT(5), p[6], p[7], p[8]));
            break;
        default:
            bootPrintf(gGsInvalidPacketMode, *(u8 *)p);
        }
    }
    result = q;
    __asm__("" : : "r"(result)); /* FAKE(asm): set the return value before closing the last run */
    final = (u32)mode << 24;
    header[0] = final;
    header[1] = run;
    return result;
}
