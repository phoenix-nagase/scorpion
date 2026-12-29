#include "gs_divide.h"

/* FAKE(expr): load the stack arguments at their original use sites. */
u8 *DivideFT3(GsVector *v0, GsVector *v1, GsVector *v2, GsUV *uv0, GsUV *volatile uv1_arg,
            GsUV *volatile uv2_arg, GsColor *volatile c0_arg, u8 *packet, void *volatile ot_arg,
            GsDivideWork *work) {
    int p, depth, flag;
    /* FAKE(asm): keep the caller inputs in saved registers during projection. */
    register GsUV *uv1 __asm__("$20");
    register GsUV *uv2 __asm__("$23");
    register GsColor *c0 __asm__("$22");
    register void *ot __asm__("$21");
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);

    links[0] = &work->corners[0];
    links[1] = &work->corners[1];
    links[2] = &work->corners[2];
    uv1 = uv1_arg;
    uv2 = uv2_arg;
    c0 = c0_arg;
    ot = ot_arg;
    work->corners[0].pos = *v0;
    work->corners[1].pos = *v1;
    work->corners[2].pos = *v2;
    if (gsProjectTriangle(&work->corners[0].pos, &work->corners[1].pos, &work->corners[2].pos,
            &work->corners[0].screen, &work->corners[1].screen, &work->corners[2].screen, &p, &depth,
            &flag) > 0) {
        gsReadDepth3(&work->corners[0].depth, &work->corners[1].depth, &work->corners[2].depth);
        work->ot = ot;
        work->color = *c0;
        work->clut = uv0->id;
        work->page = uv1->id;
        work->corners[0].uv = *(u32 *)uv0;
        work->corners[1].uv = *(u32 *)uv1;
        work->corners[2].uv = *(u32 *)uv2;
        packet = gsSplitFT3(packet, work, 0, next);
    }
    return packet;
}
