#include "gs_sort_batch.h"

GsRenderer gGsRenderer;
u32 *gGsPacket;
int gGsRenderMode, gGsLightMode, gGsFogMode, gGsLightOff, gGsFlag7;
int gGsFlag8, gGsSubdivision, gGsBlendMode, gGsFlag30, gGsHidden;
extern int gGsObjectView[];
void gsLoadRotation(void *);
void SetTransMatrix(void *);

typedef struct {
    u32 flags;
    int payload[26];
    GsModel *model;
} GsNodeBatch;

void gsSortNodeBatch(GsNodeBatch *obj, OrderingTable *ot, int shift) {
    u8 *primitives;
    GsModel *model = obj->model;
    u32 *packet, *tags, *tag;
    unsigned count, i, length, depth, offset, relative;

    gGsRenderMode = (obj->flags >> 0) & 7;
    gGsLightMode = (obj->flags >> 3) & 3;
    gGsFogMode = (obj->flags >> 5) & 1;
    gGsLightOff = (obj->flags >> 6) & 1;
    gGsFlag7 = (obj->flags >> 7) & 1;
    gGsFlag8 = (obj->flags >> 8) & 1;
    gGsSubdivision = (obj->flags >> 9) & 3;
    gGsBlendMode = (obj->flags >> 28) & 3;
    gGsFlag30 = (obj->flags >> 30) & 1;
    gGsHidden = (obj->flags >> 31) & 1;
    gsLoadRotation(gGsObjectView);
    SetTransMatrix(gGsObjectView);
    if (gGsHidden == 1)
        return;
    if (!gGsFogMode) {
        switch (gGsFogEnabled) {
        case 0:
            gGsRenderer = gsBatchTriangles;
            break;
        case 1:
            gGsRenderer = gsBatchFogTriangles;
            break;
        case 2:
            gGsRenderer = (GsRenderer)gsSingleTriangle;
            break;
        case 3:
            gGsRenderer = (GsRenderer)gsSingleFogTriangle;
            break;
        }
    } else {
        switch ((unsigned)gGsLightMode) {
        case 0:
            gGsRenderer = gsBatchTriangles;
            break;
        case 1:
            gGsRenderer = gsBatchFogTriangles;
            break;
        case 2:
            gGsRenderer = (GsRenderer)gsSingleTriangle;
            break;
        case 3:
            gGsRenderer = (GsRenderer)gsSingleFogTriangle;
            break;
        }
    }
    primitives = model->primitives;
    __asm__("" : : "r"(primitives)); /* FAKE(asm): fetch the primitive pointer before the packet */
    packet = gGsPacket;
    tags = ot->tags;
    count = gGsRenderer(primitives, model->vertices, model->normals, model->primitiveCount);
    for (i = 0; i < count; i++) {
        length = ((u8 *)packet)[3];
        depth = *packet;
        offset = ot->offset;
        depth = depth & 0xFFFFFF;
        __asm__("" : "=r"(depth) : "0"(depth)); /* FAKE(asm): keep masked depth in its own register */
        relative = depth - offset;
        depth = relative >> shift;
        depth <<= 2;
        tag = (u32 *)(depth + (u32)tags);
        *packet = (*tag & 0xFFFFFF) | (length << 24);
        *tag = (*tag & 0xFF000000) | ((u32)packet & 0xFFFFFF);
        packet = packet + length + 1;
    }
}
