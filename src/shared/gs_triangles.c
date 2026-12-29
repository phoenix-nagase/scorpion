#include "types.h"

extern u8 *gGsPacket;
extern char gGsTriangleError[];
int bootPrintf(const char *, ...);
int gsProjectF3(int *, u8 *, void *);
void gsEmitF3(u8 *, u8 *, int, u8 **);
int gsProjectFT3(int *, u8 *, void *);
void gsEmitFT3(u8 *, u8 *, int, u8 **);
int gsProjectG3(int *, u8 *, void *);
void gsEmitG3(u8 *, u8 *, int, u8 **);
int gsProjectGT3(int *, u8 *, void *);
void gsEmitGT3(u8 *, u8 *, int, u8 **);
void gsEmitFogF3(u8 *, u8 *, int, u8 **);
void gsEmitFogFT3(u8 *, u8 *, int, u8 **);
void gsEmitFogG3(u8 *, u8 *, int, u8 **);
void gsEmitFogGT3(u8 *, u8 *, int, u8 **);
void gsSingleF3(u8 *, u8 *, int, u8 *);
void gsSingleFT3(u8 *, u8 *, int, u8 *);
void gsSingleG3(u8 *, u8 *, u8 *, u8 *, int, u8 *);
void gsSingleGT3(u8 *, u8 *, u8 *, u8 *, int, u8 *);
void gsSingleFogF3(u8 *, u8 *, int, u8 *);
void gsSingleFogFT3(u8 *, u8 *, int, u8 *);
void gsSingleFogG3(u8 *, u8 *, u8 *, u8 *, int, u8 *);
void gsSingleFogGT3(u8 *, u8 *, u8 *, u8 *, int, u8 *);

int gsBatchTriangles(u8 *start, void *vertices, u8 *normals, unsigned count) {
    u8 *p = start;
    int depth;
    u8 *packet;
    unsigned i;
    int drawn = 0;

    for (i = 0; i < count; i++) {
        packet = gGsPacket;
        switch (p[3] & 0xFC) {
        case 0x20:
            if (gsProjectF3(&depth, p, vertices)) {
                gsEmitF3(p, normals, depth, &packet);
                drawn++;
            }
            break;
        case 0x24:
            if (gsProjectFT3(&depth, p, vertices)) {
                gsEmitFT3(p, normals, depth, &packet);
                drawn++;
            }
            break;
        case 0x30:
            if (gsProjectG3(&depth, p, vertices)) {
                gsEmitG3(p, normals, depth, &packet);
                drawn++;
            }
            break;
        case 0x34:
            if (gsProjectGT3(&depth, p, vertices)) {
                gsEmitGT3(p, normals, depth, &packet);
                drawn++;
            }
            break;
        case 0x28:
        case 0x2C:
        case 0x38:
        case 0x3C:
            break;
        default:
            bootPrintf(gGsTriangleError, p[0]);
            break;
        }
        gGsPacket = packet;
        p += p[1] * 4 + 4;
    }
    return drawn;
}

int gsBatchFogTriangles(u8 *start, void *vertices, u8 *normals, unsigned count) {
    u8 *p = start;
    int depth;
    u8 *packet;
    unsigned i;
    int drawn = 0;

    for (i = 0; i < count; i++) {
        packet = gGsPacket;
        switch (p[3] & 0xFC) {
        case 0x20:
            if (gsProjectF3(&depth, p, vertices)) {
                gsEmitFogF3(p, normals, depth, &packet);
                drawn++;
            }
            break;
        case 0x24:
            if (gsProjectFT3(&depth, p, vertices)) {
                gsEmitFogFT3(p, normals, depth, &packet);
                drawn++;
            }
            break;
        case 0x30:
            if (gsProjectG3(&depth, p, vertices)) {
                gsEmitFogG3(p, normals, depth, &packet);
                drawn++;
            }
            break;
        case 0x34:
            if (gsProjectGT3(&depth, p, vertices)) {
                gsEmitFogGT3(p, normals, depth, &packet);
                drawn++;
            }
            break;
        case 0x28:
        case 0x2C:
        case 0x38:
        case 0x3C:
            break;
        default:
            bootPrintf(gGsTriangleError, p[0]);
            break;
        }
        gGsPacket = packet;
        p += p[1] * 4 + 4;
    }
    return drawn;
}

int gsSingleTriangle(u8 *p, void *vertices, u8 *normals) {
    int depth;
    u8 *packet = gGsPacket;

    switch (p[3] & 0xFC) {
    case 0x20:
        if (gsProjectF3(&depth, p, vertices)) {
            gsSingleF3(p, normals + *(u16 *)(p + 8) * 8, depth, packet);
        } else {
            return 0;
        }
        break;
    case 0x24:
        if (gsProjectFT3(&depth, p, vertices)) {
            gsSingleFT3(p, normals + *(u16 *)(p + 16) * 8, depth, packet);
        } else {
            return 0;
        }
        break;
    case 0x30:
        if (gsProjectG3(&depth, p, vertices)) {
            gsSingleG3(p, normals + *(u16 *)(p + 8) * 8, normals + *(u16 *)(p + 12) * 8, normals + *(u16 *)(p + 16) * 8, depth, packet);
        } else {
            return 0;
        }
        break;
    case 0x34:
        if (gsProjectGT3(&depth, p, vertices)) {
            gsSingleGT3(p, normals + *(u16 *)(p + 16) * 8, normals + *(u16 *)(p + 20) * 8, normals + *(u16 *)(p + 24) * 8, depth, packet);
        } else {
            return 0;
        }
        break;
    case 0x28:
    case 0x2C:
    case 0x38:
    case 0x3C:
        break;
    default:
        bootPrintf(gGsTriangleError, p[0]);
        return 0;
    }
    gGsPacket = packet;
    return 1;
}

int gsSingleFogTriangle(u8 *p, void *vertices, u8 *normals) {
    int depth;
    u8 *packet = gGsPacket;

    switch (p[3] & 0xFC) {
    case 0x20:
        if (gsProjectF3(&depth, p, vertices)) {
            gsSingleFogF3(p, normals + *(u16 *)(p + 8) * 8, depth, packet);
        } else {
            return 0;
        }
        break;
    case 0x24:
        if (gsProjectFT3(&depth, p, vertices)) {
            gsSingleFogFT3(p, normals + *(u16 *)(p + 16) * 8, depth, packet);
        } else {
            return 0;
        }
        break;
    case 0x30:
        if (gsProjectG3(&depth, p, vertices)) {
            gsSingleFogG3(p, normals + *(u16 *)(p + 8) * 8, normals + *(u16 *)(p + 12) * 8, normals + *(u16 *)(p + 16) * 8, depth, packet);
        } else {
            return 0;
        }
        break;
    case 0x34:
        if (gsProjectGT3(&depth, p, vertices)) {
            gsSingleFogGT3(p, normals + *(u16 *)(p + 16) * 8, normals + *(u16 *)(p + 20) * 8, normals + *(u16 *)(p + 24) * 8, depth, packet);
        } else {
            return 0;
        }
        break;
    case 0x28:
    case 0x2C:
    case 0x38:
    case 0x3C:
        break;
    default:
        bootPrintf(gGsTriangleError, p[0]);
        return 0;
    }
    gGsPacket = packet;
    return 1;
}
