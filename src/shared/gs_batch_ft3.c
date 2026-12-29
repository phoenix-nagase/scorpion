#include "gs_batch.h"

u8 *gsSubdivideFT3(u8 *src, GsVector *vertices, GsVector *normals, u8 *initial, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    /* FAKE(asm): fix the packet cursor in s5 for the projection branches. */
    register u8 *packet __asm__("$21") = initial;
    u32 i;
    u32 neutral = 0x24808080;
    int depth, flag, p;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    for (i = 0; i < count; src += 24, i++) {
        a->pos = vertices[*(u16 *)(src + 18)];
        b->pos = vertices[*(u16 *)(src + 20)];
        c->pos = vertices[*(u16 *)(src + 22)];
        if (!(src[2] & 2)) {
            if (gsProjectLitTriangle(&a->pos, &b->pos, &c->pos, &normals[*(u16 *)(src + 16)],
            &normals[*(u16 *)(src + 16)], &normals[*(u16 *)(src + 16)], &neutral, &a->screen, &b->screen,
            &c->screen, &work->color, &b->color, &c->color, &depth, &flag) <= 0)
                continue;
        } else {
            *(u16 *)&depth = gsProjectDoubleSided(&a->pos, &b->pos, &c->pos, &a->screen, &b->screen,
            &c->screen, &p, &flag);
            gsLightThree(&normals[*(u16 *)(src + 16)], &normals[*(u16 *)(src + 16)],
            &normals[*(u16 *)(src + 16)], &neutral, &work->color, &b->color, &c->color);
        }
        {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            packet = gsSplitFT3(packet, work, 0, next);
        }
    }
    return packet;
}

u8 *gsSubdivideFogFT3(u8 *src, GsVector *vertices, GsVector *normals, u8 *initial, u32 count, int shift,
            GsOT *ot, GsDivideWork *work) {
    /* FAKE(asm): fix the packet cursor in s5 for the projection branches. */
    register u8 *packet __asm__("$21") = initial;
    u32 i;
    u32 neutral = 0x24808080;
    int depth, flag, p;
    GsCorner *a = &work->corners[0];
    GsCorner *b = &work->corners[1];
    GsCorner *c = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    for (i = 0; i < count; src += 24, i++) {
        a->pos = vertices[*(u16 *)(src + 18)];
        b->pos = vertices[*(u16 *)(src + 20)];
        c->pos = vertices[*(u16 *)(src + 22)];
        if (!(src[2] & 2)) {
            if (gsProjectFogTriangle(&a->pos, &b->pos, &c->pos, &normals[*(u16 *)(src + 16)],
            &normals[*(u16 *)(src + 16)], &normals[*(u16 *)(src + 16)], &neutral, &a->screen, &b->screen,
            &c->screen, &work->color, &b->color, &c->color, &depth, &flag) <= 0)
                continue;
        } else {
            *(u16 *)&depth = gsProjectDoubleSided(&a->pos, &b->pos, &c->pos, &a->screen, &b->screen,
            &c->screen, &p, &flag);
            gsFogThree(&normals[*(u16 *)(src + 16)], &normals[*(u16 *)(src + 16)],
            &normals[*(u16 *)(src + 16)], &neutral, p, &work->color, &b->color, &c->color);
        }
        {
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            work->color.code = (gGsFlag30 << 1) | src[3];
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            packet = gsSplitFT3(packet, work, 0, next);
        }
    }
    return packet;
}

/* FAKE(expr): load the ordering table after setting the corner links. */
u8 *gsSubdivideUnlitFT3(u8 *src, GsVector *vertices, GsVector *normals, u8 *initial, u32 count, int shift,
            GsOT *volatile otArg, GsDivideWork *work) {
    /* FAKE(asm): preserve the ordering table through projection. */
    register GsOT *ot __asm__("$23");
    int p, depth, flag;
    /* FAKE(asm): fix the packet cursor in s5 for the projection branches. */
    register u8 *packet __asm__("$21") = initial;
    u32 i;
    u32 neutral = 0x24808080;
    /* FAKE(asm): retain the corner addresses across the depth read. */
    register GsCorner *a __asm__("$19") = &work->corners[0];
    register GsCorner *b __asm__("$18") = &work->corners[1];
    register GsCorner *c __asm__("$17") = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);
    links[0] = a;
    links[1] = b;
    links[2] = c;
    ot = otArg;
    for (i = 0; i < count; src += 24, i++) {
        a->pos = vertices[*(u16 *)(src + 18)];
        b->pos = vertices[*(u16 *)(src + 20)];
        c->pos = vertices[*(u16 *)(src + 22)];
        if (!(src[2] & 2)) {
            if (gsProjectTriangle(&a->pos, &b->pos, &c->pos, &a->screen, &b->screen, &c->screen, &p, &depth,
            &flag) <= 0)
                continue;
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
        } else {
            *(u16 *)&depth = gsProjectDoubleSided(&a->pos, &b->pos, &c->pos, &a->screen, &b->screen,
            &c->screen, &p, &flag);
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
        }
        {
            work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
            *(u32 *)&work->color = neutral;
            work->color.code = (gGsFlag30 << 1) | src[3];
            work->clut = *(u16 *)(src + 6);
            work->page = *(u16 *)(src + 10);
            a->uv = *(u32 *)(src + 4);
            b->uv = *(u32 *)(src + 8);
            c->uv = *(u32 *)(src + 12);
            packet = gsSplitFT3(packet, work, 0, next);
        }
    }
    return packet;
}
