#include "gs_divide.h"

/* FAKE(expr): load the stack arguments at their original use sites. */
u8 *DivideG3(GsVector *v0, GsVector *v1, GsVector *v2, GsColor *c0, GsColor *volatile c1_arg,
            GsColor *volatile c2_arg, u8 *packet, void *volatile ot_arg, GsDivideWork *work) {
    int p, depth, flag;
    /* FAKE(asm): keep the caller inputs in saved registers during projection. */
    register GsColor *c1 __asm__("$21");
    register GsColor *c2 __asm__("$22");
    register void *ot __asm__("$20");
    GsCorner *next = &work->corners[3];
    GsCorner **links = (GsCorner **)((u8 *)work + 168);

    links[0] = &work->corners[0];
    links[1] = &work->corners[1];
    links[2] = &work->corners[2];
    c1 = c1_arg;
    c2 = c2_arg;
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
        work->corners[0].color = *(u32 *)c0;
        work->corners[1].color = *(u32 *)c1;
        work->corners[2].color = *(u32 *)c2;
        packet = gsSplitG3(packet, work, 0, next);
    }
    return packet;
}
