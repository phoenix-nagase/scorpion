#include "gs_divide.h"

/* FAKE(expr): load the stack arguments at their original use sites. */
u8 *DivideGT4(GsVector *v0, GsVector *v1, GsVector *v2, GsVector *v3, GsUV *volatile uv0_arg,
            GsUV *volatile uv1_arg, GsUV *volatile uv2_arg, GsUV *volatile uv3_arg,
            GsColor *volatile c0_arg, GsColor *c1, GsColor *c2, GsColor *c3, u8 *volatile packetArg,
            void *volatile ot_arg, GsDivideWork *volatile workArg) {
    GsDivideWork *work = workArg;
    u8 *packet = packetArg;
    int p, depth, flag;
    /* FAKE(asm): keep the caller inputs in saved registers during projection. */
    register GsUV *uv0 __asm__("$19");
    register GsUV *uv1 __asm__("$20");
    register GsUV *uv2 __asm__("$23");
    GsUV *uv3;
    /* FAKE(asm): preserve the color and ordering table across calls. */
    register GsColor *c0 __asm__("$22");
    register void *ot __asm__("$21");
    GsCorner *next = &work->corners[4];
    GsCorner **links = (GsCorner **)((u8 *)work + 240);

    links[0] = &work->corners[0];
    links[1] = &work->corners[1];
    links[2] = &work->corners[2];
    links[3] = &work->corners[3];
    uv0 = uv0_arg;
    uv1 = uv1_arg;
    uv2 = uv2_arg;
    uv3 = uv3_arg;
    c0 = c0_arg;
    ot = ot_arg;
    work->corners[0].pos = *v0;
    work->corners[1].pos = *v1;
    work->corners[2].pos = *v2;
    work->corners[3].pos = *v3;
    if (gsProjectQuad(&work->corners[0].pos, &work->corners[1].pos, &work->corners[2].pos,
            &work->corners[3].pos, &work->corners[0].screen, &work->corners[1].screen,
            &work->corners[2].screen, &work->corners[3].screen, &p, &depth, &flag) > 0) {
        gsReadDepth4(&work->corners[0].depth, &work->corners[1].depth, &work->corners[2].depth,
            &work->corners[3].depth);
        work->ot = ot;
        work->color = *c0;
        work->clut = uv0->id;
        work->page = uv1->id;
        work->corners[0].uv = *(u32 *)uv0;
        work->corners[1].uv = *(u32 *)uv1;
        work->corners[2].uv = *(u32 *)uv2;
        work->corners[3].uv = *(u32 *)uv3;
        work->corners[0].color = *(u32 *)c0;
        work->corners[1].color = *(u32 *)c1;
        work->corners[2].color = *(u32 *)c2;
        work->corners[3].color = *(u32 *)c3;
        packet = gsSplitGT4(packet, work, 0, next);
    }
    return packet;
}
