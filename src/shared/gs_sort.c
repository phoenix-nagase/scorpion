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
} GsObject;

extern int gGsSubdivision, gGsLightOff, gGsLightMode, gGsFogMode, gGsFlag30;
extern int gGsScreenWidth, gGsScreenHeight;
extern u8 *gGsPacket;
extern char gGsPrimitiveError[];
int bootPrintf(const char *, ...);
u8 *gsDispatchF3(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchFT3(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchG3(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchGT3(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchF4(void *, void *, void *, u8 *, int, int, void *, void *);
u8 *gsColorF3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsColorF4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsDispatchFT4(void *, void *, void *, u8 *, int, int, void *, ...); /* PROTO: work is only passed when subdivision is active */
u8 *gsDispatchG4(void *, void *, void *, u8 *, int, int, void *, ...); /* PROTO: work is only passed when subdivision is active */
u8 *gsDispatchGT4(void *, void *, void *, u8 *, int, int, void *, ...); /* PROTO: work is only passed when subdivision is active */
u8 *gsColorG3(void *, void *, u8 *, int, int, void *);
u8 *gsColorFT3(void *, void *, u8 *, int, int, void *);
u8 *gsColorGT3(void *, void *, u8 *, int, int, void *);
u8 *gsColorG4(void *, void *, u8 *, int, int, void *);
u8 *gsColorFT4(void *, void *, u8 *, int, int, void *);
u8 *gsColorGT4(void *, void *, u8 *, int, int, void *);
u8 *gsSubdivideColorF3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorF4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorG3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorFT3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorGT3(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorG4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorFT4(void *, void *, u8 *, int, int, void *, void *);
u8 *gsSubdivideColorGT4(void *, void *, u8 *, int, int, void *, void *);

void GsSortObject4(GsObject *obj, void *ot, int shift, int *work) {
    u8 *p;
    int remaining;
    void *vertices, *normals;
    gGsLightMode = (obj->flags >> 3) & 3;
    gGsFogMode = (obj->flags >> 5) & 1;
    gGsLightOff = (obj->flags >> 6) & 1;
    gGsSubdivision = (obj->flags >> 9) & 7;
    gGsFlag30 = (obj->flags >> 30) & 1;
    if (obj->flags >> 31)
        return;
    p = obj->model->primitives;
    remaining = obj->model->primitiveCount;
    vertices = obj->model->vertices;
    normals = obj->model->normals;
    if (!gGsSubdivision) {
        while (remaining) {
            int mode = p[3] & 0xFD;
            switch (mode) {
            case 0x20:
                gGsPacket = gsDispatchF3(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 16;
                break;
            case 0x24:
                gGsPacket = gsDispatchFT3(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 24;
                break;
            case 0x30:
                gGsPacket = gsDispatchG3(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 20;
                break;
            case 0x34:
                gGsPacket = gsDispatchGT3(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 28;
                break;
            case 0x28:
                gGsPacket = gsDispatchF4(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 20;
                break;
            case 0x21:
                gGsPacket = gsColorF3(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 16;
                break;
            case 0x29:
                gGsPacket = gsColorF4(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 16;
                break;
            case 0x2C:
                gGsPacket = gsDispatchFT4(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 32;
                break;
            case 0x38:
                gGsPacket = gsDispatchG4(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 24;
                break;
            case 0x3C:
                gGsPacket = gsDispatchGT4(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 36;
                break;
            case 0x31:
                gGsPacket = gsColorG3(p, vertices, gGsPacket, *(u16 *)p, shift, ot);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 24;
                break;
            case 0x25:
                gGsPacket = gsColorFT3(p, vertices, gGsPacket, *(u16 *)p, shift, ot);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 28;
                break;
            case 0x35:
                gGsPacket = gsColorGT3(p, vertices, gGsPacket, *(u16 *)p, shift, ot);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 36;
                break;
            case 0x39:
                gGsPacket = gsColorG4(p, vertices, gGsPacket, *(u16 *)p, shift, ot);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 28;
                break;
            case 0x2D:
                gGsPacket = gsColorFT4(p, vertices, gGsPacket, *(u16 *)p, shift, ot);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 32;
                break;
            case 0x3D:
                gGsPacket = gsColorGT4(p, vertices, gGsPacket, *(u16 *)p, shift, ot);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 44;
                break;
            default:
                bootPrintf(gGsPrimitiveError, mode, p);
            }
        }
    } else {
        int width = gGsScreenWidth, height = gGsScreenHeight;
        work[0] = gGsSubdivision;
        work[1] = width;
        work[2] = height;
        while (remaining) {
            int mode = p[3] & 0xFD;
            switch (mode) {
            case 0x20:
                gGsPacket = gsDispatchF3(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 16;
                break;
            case 0x24:
                gGsPacket = gsDispatchFT3(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 24;
                break;
            case 0x30:
                gGsPacket = gsDispatchG3(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 20;
                break;
            case 0x34:
                gGsPacket = gsDispatchGT3(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 28;
                break;
            case 0x28:
                gGsPacket = gsDispatchF4(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 20;
                break;
            case 0x21:
                gGsPacket = gsSubdivideColorF3(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 16;
                break;
            case 0x29:
                gGsPacket = gsSubdivideColorF4(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 16;
                break;
            case 0x2C:
                gGsPacket = gsDispatchFT4(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 32;
                break;
            case 0x38:
                gGsPacket = gsDispatchG4(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 24;
                break;
            case 0x3C:
                gGsPacket = gsDispatchGT4(p, vertices, normals, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 36;
                break;
            case 0x31:
                gGsPacket = gsSubdivideColorG3(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 24;
                break;
            case 0x25:
                gGsPacket = gsSubdivideColorFT3(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 28;
                break;
            case 0x35:
                gGsPacket = gsSubdivideColorGT3(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 36;
                break;
            case 0x39:
                gGsPacket = gsSubdivideColorG4(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 28;
                break;
            case 0x2D:
                gGsPacket = gsSubdivideColorFT4(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 32;
                break;
            case 0x3D:
                gGsPacket = gsSubdivideColorGT4(p, vertices, gGsPacket, *(u16 *)p, shift, ot, work);
                remaining -= *(u16 *)p;
                p += *(u16 *)p * 44;
                break;
            default:
                bootPrintf(gGsPrimitiveError, mode, p);
            }
        }
    }
}
