#include "types.h"

typedef struct {
    void *vertices;
    int vertexCount;
    void *normals;
    int normalCount;
    u8 *primitives;
    int primitiveCount;
} GsModel;

typedef struct {
    u32 flags;
    void *coord;
    GsModel *model;
    u8 *packets;
} GsLinkedObject;

extern int gGsSubdivision, gGsLightOff, gGsLightMode, gGsFogMode, gGsFlag30;
extern int gGsScreenWidth, gGsScreenHeight;
extern u8 *gGsPacket;
extern u16 gGsBufferIndex;
extern char gGsPacketError[], gGsAltPacketError[];
int bootPrintf(const char *, ...);
u8 *gsDispatchF3(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchFT3(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchG3(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchGT3(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchF4(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorF3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsColorF3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorF4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsColorF4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchFT4(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchG4(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchGT4(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorG3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsColorG3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorFT3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsColorFT3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorGT3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsColorGT3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorG4(void *, void *, u8 *, ...); /* PROTO: second buffer omits count */
u8 *gsColorG4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorFT4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsColorFT4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorGT4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsColorGT4(void *, void *, u8 *, int, int, void *, void *);

void gsSortLinkedObject(GsLinkedObject *obj, void *ot, int shift, int *work) {
    u8 *p, *packet;
    void *vertices, *normals;
    gGsLightMode = (obj->flags >> 3) & 3;
    gGsFogMode = (obj->flags >> 5) & 1;
    gGsLightOff = (obj->flags >> 6) & 1;
    gGsSubdivision = (obj->flags >> 9) & 7;
    gGsFlag30 = (obj->flags >> 30) & 1;
    if (obj->flags >> 31)
        return;
    if (gGsSubdivision) {
        int width = gGsScreenWidth, height = gGsScreenHeight;
        work[0] = gGsSubdivision;
        work[1] = width;
        work[2] = height;
    }
    p = obj->model->primitives;
    packet = obj->packets;
    vertices = obj->model->vertices;
    normals = obj->model->normals;
    if (gGsBufferIndex != 1) {
        do {
            u8 *next;
            int mode = packet[3] & 0xFD;
            switch (mode) {
            case 0x20:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchF3(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchF3(p, vertices, normals, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 16;
                break;
            case 0x24:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchFT3(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchFT3(p, vertices, normals, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 24;
                break;
            case 0x30:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchG3(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchG3(p, vertices, normals, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 20;
                break;
            case 0x34:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchGT3(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchGT3(p, vertices, normals, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 28;
                break;
            case 0x28:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchF4(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchF4(p, vertices, normals, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 20;
                break;
            case 0x21:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorF3(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorF3(p, vertices, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 16;
                break;
            case 0x29:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorF4(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorF4(p, vertices, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 16;
                break;
            case 0x2C:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchFT4(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchFT4(p, vertices, normals, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 32;
                break;
            case 0x38:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchG4(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchG4(p, vertices, normals, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 24;
                break;
            case 0x3C:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchGT4(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchGT4(p, vertices, normals, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 36;
                break;
            case 0x31:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorG3(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorG3(p, vertices, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 24;
                break;
            case 0x25:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorFT3(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorFT3(p, vertices, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 28;
                break;
            case 0x35:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorGT3(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorGT3(p, vertices, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 36;
                break;
            case 0x39:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorG4(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorG4(p, vertices, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 28;
                break;
            case 0x2D:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorFT4(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorFT4(p, vertices, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 32;
                break;
            case 0x3D:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorGT4(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorGT4(p, vertices, packet + 8, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 44;
                break;
            default:
                bootPrintf(gGsPacketError, mode, packet);
            }
            next = (u8 *)(*(u32 *)packet & 0xFFFFFF);
            if (!next)
                break;
            packet = next;
        } while (1);
    } else {
        do {
            u8 *next;
            int mode = packet[3] & 0xFD;
            switch (mode) {
            case 0x20:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchF3(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchF3(p, vertices, normals, packet + 28, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 16;
                break;
            case 0x24:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchFT3(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchFT3(p, vertices, normals, packet + 40, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 24;
                break;
            case 0x30:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchG3(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchG3(p, vertices, normals, packet + 36, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 20;
                break;
            case 0x34:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchGT3(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchGT3(p, vertices, normals, packet + 48, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 28;
                break;
            case 0x28:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchF4(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchF4(p, vertices, normals, packet + 32, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 20;
                break;
            case 0x21:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorF3(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorF3(p, vertices, packet + 28, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 16;
                break;
            case 0x29:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorF4(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorF4(p, vertices, packet + 32, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 16;
                break;
            case 0x2C:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchFT4(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchFT4(p, vertices, normals, packet + 48, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 32;
                break;
            case 0x38:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchG4(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchG4(p, vertices, normals, packet + 44, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 24;
                break;
            case 0x3C:
                if (gGsSubdivision)
                    gGsPacket = gsDispatchGT4(p, vertices, normals, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsDispatchGT4(p, vertices, normals, packet + 60, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 36;
                break;
            case 0x31:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorG3(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorG3(p, vertices, packet + 36, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 24;
                break;
            case 0x25:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorFT3(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorFT3(p, vertices, packet + 40, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 28;
                break;
            case 0x35:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorGT3(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorGT3(p, vertices, packet + 48, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 36;
                break;
            case 0x39:
                if (gGsSubdivision)
                    /* The second buffer omits the count on this path. */
                    gGsPacket = gsSubdivideColorG4(p, vertices, gGsPacket, shift, ot, work);
                else
                    gsColorG4(p, vertices, packet + 44, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 28;
                break;
            case 0x2D:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorFT4(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorFT4(p, vertices, packet + 48, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 32;
                break;
            case 0x3D:
                if (gGsSubdivision)
                    gGsPacket = gsSubdivideColorGT4(p, vertices, gGsPacket, *(int *)(packet + 4), shift, ot, work);
                else
                    gsColorGT4(p, vertices, packet + 60, *(int *)(packet + 4), shift, ot, work);
                p += *(int *)(packet + 4) * 44;
                break;
            default:
                bootPrintf(gGsAltPacketError, mode, packet);
            }
            next = (u8 *)(*(u32 *)packet & 0xFFFFFF);
            if (!next)
                break;
            packet = next;
        } while (1);
    }
}
