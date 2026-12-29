#include "gs_batch.h"

u8 *gsSubdivideGT3(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    int depth, flag;
    u32 i;
    u32 neutral = 0x34808080;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    for (i = 0; i < count; i++, src += 28) {
        a->pos = vertices[*(u16 *)(src + 18)];
        b->pos = vertices[*(u16 *)(src + 22)];
        c->pos = vertices[*(u16 *)(src + 26)];
        if (gsProjectLitTriangle(&a->pos, &b->pos, &c->pos, &normals[*(u16 *)(src + 16)],
            &normals[*(u16 *)(src + 20)], &normals[*(u16 *)(src + 24)], &neutral, &a->screen, &b->screen,
            &c->screen, &a->color, &b->color, &c->color, &depth, &flag) > 0) {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            packet = gsSplitGT3(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideFogGT3(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    int depth, flag;
    u32 i;
    u32 neutral = 0x34808080;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    for (i = 0; i < count; i++, src += 28) {
        a->pos = vertices[*(u16 *)(src + 18)];
        b->pos = vertices[*(u16 *)(src + 22)];
        c->pos = vertices[*(u16 *)(src + 26)];
        if (gsProjectFogTriangle(&a->pos, &b->pos, &c->pos, &normals[*(u16 *)(src + 16)],
            &normals[*(u16 *)(src + 20)], &normals[*(u16 *)(src + 24)], &neutral, &a->screen, &b->screen,
            &c->screen, &a->color, &b->color, &c->color, &depth, &flag) > 0) {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            packet = gsSplitGT3(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideUnlitGT3(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    int p, depth, flag;
    u32 i;
    u32 neutral = 0x34808080;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    for (i = 0; i < count; i++, src += 28) {
        a->pos = vertices[*(u16 *)(src + 18)];
        b->pos = vertices[*(u16 *)(src + 22)];
        c->pos = vertices[*(u16 *)(src + 26)];
        if (gsProjectTriangle(&a->pos, &b->pos, &c->pos, &a->screen, &b->screen, &c->screen, &p, &depth,
            &flag) > 0) {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->color = neutral;
            b->color = neutral;
            c->color = neutral;
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            packet = gsSplitGT3(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideColorGT3(u8 *src, GsVector *vertices, u8 *packet, u32 count, int shift, GsOT *ot,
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
    for (i = 0; i < count; i++, src += 36) {
        a->pos = vertices[*(u16 *)(src + 28)];
        b->pos = vertices[*(u16 *)(src + 30)];
        c->pos = vertices[*(u16 *)(src + 32)];
        if (gsProjectTriangle(&a->pos, &b->pos, &c->pos, &a->screen, &b->screen, &c->screen, &p, &depth,
            &flag) > 0) {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | (src[3] & 0xFE);
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->color = *(u32 *)(src + 16);
            b->color = *(u32 *)(src + 20);
            c->color = *(u32 *)(src + 24);
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            packet = gsSplitGT3(packet, work, 0, next);
        }
    }
    return packet;
}
