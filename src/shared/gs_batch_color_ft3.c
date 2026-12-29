#include "gs_batch.h"

/* FAKE(expr): delay loading the ordering table until the links are initialized. */
u8 *gsSubdivideColorFT3(u8 *src, GsVector *vertices, u8 *initial, u32 count, int shift,
            GsOT *volatile otArg, GsDivideWork *work) {
    /* FAKE(asm): hold the ordering table and packet across projection calls. */
    register GsOT *ot __asm__("$23");
    register u8 *packet __asm__("$21") = initial;
    int p, depth, flag;
    u32 i;
    /* FAKE(asm): keep the three corner pointers in saved registers. */
    register GsCorner *a __asm__("$19") = &work->corners[0];
    register GsCorner *b __asm__("$18") = &work->corners[1];
    register GsCorner *c __asm__("$17") = &work->corners[2];
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);

    links[0] = a;
    links[1] = b;
    links[2] = c;
    ot = otArg;
    for (i = 0; i < count; src += 28, i++) {
        a->pos = vertices[*(u16 *)(src + 20)];
        b->pos = vertices[*(u16 *)(src + 22)];
        c->pos = vertices[*(u16 *)(src + 24)];
        if (!(src[2] & 2)) {
            if (gsProjectTriangle(&a->pos, &b->pos, &c->pos, &a->screen, &b->screen,
                    &c->screen, &p, &depth, &flag) <= 0)
                continue;
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
        } else {
            *(u16 *)&depth = gsProjectDoubleSided(&a->pos, &b->pos, &c->pos,
                    &a->screen, &b->screen, &c->screen, &p, &flag);
            gsReadDepth3(&a->depth, &b->depth, &c->depth);
        }
        work->ot = ot->origin + (((u16)depth - ot->offset) >> shift);
        *(u32 *)&work->color = *(u32 *)(src + 16);
        work->color.code = (gGsFlag30 << 1) | (src[3] & 0xFE);
        work->clut = *(u16 *)(src + 6);
        work->page = *(u16 *)(src + 10);
        a->uv = *(u32 *)(src + 4);
        b->uv = *(u32 *)(src + 8);
        c->uv = *(u32 *)(src + 12);
        packet = gsSplitFT3(packet, work, 0, next);
    }
    return packet;
}
