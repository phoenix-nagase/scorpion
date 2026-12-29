#include "gs_batch.h"

u8 *gsSubdivideF3(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift, GsOT *ot,
            GsDivideWork *work) {
    int depth, flag;
    u32 i;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    for (i = 0; i < count; src += 16, i++) {
        a->pos = vertices[*(u16 *)(src + 10)];
        b->pos = vertices[*(u16 *)(src + 12)];
        c->pos = vertices[*(u16 *)(src + 14)];
        if (gsProjectLitTriangle(&a->pos, &b->pos, &c->pos, &normals[*(u16 *)(src + 8)],
            &normals[*(u16 *)(src + 8)], &normals[*(u16 *)(src + 8)], src + 4, &a->screen, &b->screen,
            &c->screen, &work->color, &b->color, &c->color, &depth, &flag) > 0) {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitF3(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideFogF3(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    int depth, flag;
    u32 i;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    for (i = 0; i < count; src += 16, i++) {
        a->pos = vertices[*(u16 *)(src + 10)];
        b->pos = vertices[*(u16 *)(src + 12)];
        c->pos = vertices[*(u16 *)(src + 14)];
        if (gsProjectFogTriangle(&a->pos, &b->pos, &c->pos, &normals[*(u16 *)(src + 8)],
            &normals[*(u16 *)(src + 8)], &normals[*(u16 *)(src + 8)], src + 4, &a->screen, &b->screen,
            &c->screen, &work->color, &b->color, &c->color, &depth, &flag) > 0) {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitF3(packet, work, 0, next);
        }
    }
    return packet;
}

/* FAKE(expr): load the ordering table after setting the corner links. */
u8 *gsSubdivideUnlitF3(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *volatile otArg, GsDivideWork *work) {
    GsOT *ot;
    int p, depth, flag;
    u32 i;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    ot = otArg;
    for (i = 0; i < count; i++, src += 16) {
        a->pos = vertices[*(u16 *)(src + 10)];
        b->pos = vertices[*(u16 *)(src + 12)];
        c->pos = vertices[*(u16 *)(src + 14)];
        if (gsProjectTriangle(&a->pos, &b->pos, &c->pos, &a->screen, &b->screen, &c->screen, &p, &depth,
            &flag) > 0) {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            *(u32 *)&work->color = *(u32 *)(src + 4);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitF3(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideColorF3(u8 *src, GsVector *vertices, u8 *packet, u32 count, int shift, GsOT *ot,
            GsDivideWork *work) {
    int p, depth, flag;
    u32 i;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    for (i = 0; i < count; i++, src += 16) {
        a->pos = vertices[*(u16 *)(src + 8)];
        b->pos = vertices[*(u16 *)(src + 10)];
        c->pos = vertices[*(u16 *)(src + 12)];
        if (gsProjectTriangle(&a->pos, &b->pos, &c->pos, &a->screen, &b->screen, &c->screen, &p, &depth,
            &flag) > 0) {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            *(u32 *)&work->color = *(u32 *)(src + 4);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitF3(packet, work, 0, next);
        }
    }
    return packet;
}
