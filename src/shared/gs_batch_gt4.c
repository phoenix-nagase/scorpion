#include "gs_batch.h"

u8 *gsSubdivideGT4(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    int p, depth, flag;
    u32 i;
    u32 neutral = 0x3C808080;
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
    for (i = 0; i < count; i++, src += 36) {
        a->pos = vertices[*(u16 *)(src + 22)];
        b->pos = vertices[*(u16 *)(src + 26)];
        c->pos = vertices[*(u16 *)(src + 30)];
        d->pos = vertices[*(u16 *)(src + 34)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            gsLightThree(&normals[*(u16 *)(src + 20)], &normals[*(u16 *)(src + 24)],
            &normals[*(u16 *)(src + 28)], &neutral, &a->color, &b->color, &c->color);
            gsLightOne(&normals[*(u16 *)(src + 32)], &neutral, &d->color);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = ((u8)((gGsFlag30 << 1) | src[3])) & 0xFE;
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            d->uv = *(u32 *)(src + 16);
            packet = gsSplitGT4(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideFogGT4(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    int p, depth, flag;
    u32 i;
    u32 neutral = 0x3C808080;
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
    for (i = 0; i < count; i++, src += 36) {
        a->pos = vertices[*(u16 *)(src + 22)];
        b->pos = vertices[*(u16 *)(src + 26)];
        c->pos = vertices[*(u16 *)(src + 30)];
        d->pos = vertices[*(u16 *)(src + 34)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            gsFogThree(&normals[*(u16 *)(src + 20)], &normals[*(u16 *)(src + 24)],
            &normals[*(u16 *)(src + 28)], &neutral, p, &a->color, &b->color, &c->color);
            gsFogOne(&normals[*(u16 *)(src + 32)], &neutral, p, &d->color);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            d->uv = *(u32 *)(src + 16);
            packet = gsSplitGT4(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideUnlitGT4(u8 *src, GsVector *vertices, GsVector *normals, u8 *packet, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    int p, depth, flag;
    u32 i;
    u32 neutral = 0x3C808080;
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
    for (i = 0; i < count; i++, src += 36) {
        a->pos = vertices[*(u16 *)(src + 22)];
        b->pos = vertices[*(u16 *)(src + 26)];
        c->pos = vertices[*(u16 *)(src + 30)];
        d->pos = vertices[*(u16 *)(src + 34)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->color = neutral;
            b->color = neutral;
            c->color = neutral;
            d->color = neutral;
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            d->uv = *(u32 *)(src + 16);
            packet = gsSplitGT4(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideColorGT4(u8 *src, GsVector *vertices, u8 *packet, u32 count, int shift, GsOT *ot,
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
    for (i = 0; i < count; i++, src += 44) {
        a->pos = vertices[*(u16 *)(src + 36)];
        b->pos = vertices[*(u16 *)(src + 38)];
        c->pos = vertices[*(u16 *)(src + 40)];
        d->pos = vertices[*(u16 *)(src + 42)];
        if (gsProjectQuad(&a->pos, &b->pos, &c->pos, &d->pos, &a->screen, &b->screen, &c->screen, &d->screen,
            &p, &depth, &flag) > 0) {
            gsReadDepth4(&a->depth, &b->depth, &c->depth, &d->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | (src[3] & 0xFE);
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->color = *(u32 *)(src + 20);
            b->color = *(u32 *)(src + 24);
            c->color = *(u32 *)(src + 28);
            d->color = *(u32 *)(src + 32);
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            d->uv = *(u32 *)(src + 16);
            packet = gsSplitGT4(packet, work, 0, next);
        }
    }
    return packet;
}
