#include "gs_batch.h"

u8 *gsSubdivideF4(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift, GsOT *ot,
            GsDivideWork *work) {
    int p, depth, flag;
    u32 i;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *d = &work->corners[3];
    GsCorner *next = &work->corners[4];
    GsCorner **links = (GsCorner **)((u8 *)work + 240);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    links[3] = d;
    for (i = 0; i < count; i++, src += 20) {
        a->pos = vertices[*(u16 *)(src + 10)];
        b->pos = vertices[*(u16 *)(src + 12)];
        c->pos = vertices[*(u16 *)(src + 14)];
        d->pos = vertices[*(u16 *)(src + 16)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            gsLightOne(&normals[*(u16 *)(src + 8)], src + 4, &work->color);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitF4(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideFogF4(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    int p, depth, flag;
    u32 i;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *d = &work->corners[3];
    GsCorner *next = &work->corners[4];
    GsCorner **links = (GsCorner **)((u8 *)work + 240);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    links[3] = d;
    for (i = 0; i < count; i++, src += 20) {
        a->pos = vertices[*(u16 *)(src + 10)];
        b->pos = vertices[*(u16 *)(src + 12)];
        c->pos = vertices[*(u16 *)(src + 14)];
        d->pos = vertices[*(u16 *)(src + 16)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            gsFogOne(&normals[*(u16 *)(src + 8)], src + 4, p, &work->color);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitF4(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideUnlitF4(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    int p, depth, flag;
    u32 i;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *d = &work->corners[3];
    GsCorner *next = &work->corners[4];
    GsCorner **links = (GsCorner **)((u8 *)work + 240);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    links[3] = d;
    for (i = 0; i < count; i++, src += 20) {
        a->pos = vertices[*(u16 *)(src + 10)];
        b->pos = vertices[*(u16 *)(src + 12)];
        c->pos = vertices[*(u16 *)(src + 14)];
        d->pos = vertices[*(u16 *)(src + 16)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            *(u32 *)&work->color = *(u32 *)(src + 4);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitF4(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideColorF4(u8 *src, GsVector *vertices, u8 *packet, u32 count, int shift, GsOT *ot,
            GsDivideWork *work) {
    int p, depth, flag;
    u32 i;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *d = &work->corners[3];
    GsCorner *next = &work->corners[4];
    GsCorner **links = (GsCorner **)((u8 *)work + 240);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    links[3] = d;
    for (i = 0; i < count; i++, src += 16) {
        a->pos = vertices[*(u16 *)(src + 8)];
        b->pos = vertices[*(u16 *)(src + 10)];
        c->pos = vertices[*(u16 *)(src + 12)];
        d->pos = vertices[*(u16 *)(src + 14)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            *(u32 *)&work->color = *(u32 *)(src + 4);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitF4(packet, work, 0, next);
        }
    }
    return packet;
}
