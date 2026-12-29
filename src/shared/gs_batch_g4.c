#include "gs_batch.h"

u8 *gsSubdivideG4(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift, GsOT *ot,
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
    for (i = 0; i < count; src += 24, i++) {
        a->pos = vertices[*(u16 *)(src + 10)];
        b->pos = vertices[*(u16 *)(src + 14)];
        c->pos = vertices[*(u16 *)(src + 18)];
        d->pos = vertices[*(u16 *)(src + 22)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            gsLightThree(&normals[*(u16 *)(src + 8)], &normals[*(u16 *)(src + 12)],
            &normals[*(u16 *)(src + 16)], src + 4, &a->color, &b->color, &c->color);
            gsLightOne(&normals[*(u16 *)(src + 20)], src + 4, &d->color);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitG4(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideFogG4(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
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
    for (i = 0; i < count; src += 24, i++) {
        a->pos = vertices[*(u16 *)(src + 10)];
        b->pos = vertices[*(u16 *)(src + 14)];
        c->pos = vertices[*(u16 *)(src + 18)];
        d->pos = vertices[*(u16 *)(src + 22)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            gsFogThree(&normals[*(u16 *)(src + 8)], &normals[*(u16 *)(src + 12)],
            &normals[*(u16 *)(src + 16)], src + 4, p, &a->color, &b->color, &c->color);
            gsFogOne(&normals[*(u16 *)(src + 20)], src + 4, p, &d->color);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            packet = gsSplitG4(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideUnlitG4(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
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
    for (i = 0; i < count; i++, src += 24) {
        a->pos = vertices[*(u16 *)(src + 10)];
        b->pos = vertices[*(u16 *)(src + 14)];
        c->pos = vertices[*(u16 *)(src + 18)];
        d->pos = vertices[*(u16 *)(src + 22)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            a->color = *(u32 *)(src + 4);
            b->color = *(u32 *)(src + 4);
            c->color = *(u32 *)(src + 4);
            d->color = *(u32 *)(src + 4);
            packet = gsSplitG4(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideColorG4(u8 *src, GsVector *vertices, u8 *packet, u32 count, int shift, GsOT *ot,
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
    for (i = 0; i < count; i++, src += 28) {
        a->pos = vertices[*(u16 *)(src + 20)];
        b->pos = vertices[*(u16 *)(src + 22)];
        c->pos = vertices[*(u16 *)(src + 24)];
        d->pos = vertices[*(u16 *)(src + 26)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            a->color = *(u32 *)(src + 4);
            b->color = *(u32 *)(src + 8);
            c->color = *(u32 *)(src + 12);
            d->color = *(u32 *)(src + 16);
            packet = gsSplitG4(packet, work, 0, next);
        }
    }
    return packet;
}
