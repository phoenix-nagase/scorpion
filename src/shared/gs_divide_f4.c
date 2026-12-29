#include "gs_divide.h"

/* FAKE(expr): load the stack arguments at their original use sites. */
u8 *DivideF4(GsVector *v0, GsVector *v1, GsVector *v2, GsVector *v3, GsColor *volatile c0_arg, u8 *packet,
            void *volatile ot_arg, GsDivideWork *work) {
    int p, depth, flag;
    /* FAKE(asm): keep the caller inputs in saved registers during projection. */
    register GsColor *c0 __asm__("$20");
    register void *ot __asm__("$19");
    GsCorner *next = &work->corners[4];
    GsCorner **links = (GsCorner **)((u8 *)work + 240);

    links[0] = &work->corners[0];
    links[1] = &work->corners[1];
    links[2] = &work->corners[2];
    links[3] = &work->corners[3];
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
        packet = gsSplitF4(packet, work, 0, next);
    }
    return packet;
}
