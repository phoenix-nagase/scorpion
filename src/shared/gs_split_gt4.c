#include "gs_split.h"

u8 *gsSplitGT4(u8 *packet, GsDivideWork *config, int depth, GsCorner *scratch) {
    REG(u8 *,out,4) = packet;
    REG(GsDivideWork *,work,5) = config;
    REG(int,level,6) = depth;
    REG(u8 *,frame,7) = (u8 *)scratch;
    REG(int,test,1);
    REG(int,sum,3);
    REG(int,mid,2);
    REG(u8 *,result,2);
    REG(u32,halfW,2);
    REG(u32,halfH,3);
    REG(GsCorner *,p,8);
    REG(GsCorner *,q,9);
    REG(GsCorner *,r,10);
    REG(GsCorner *,s,11);
    REG(int,a,12);
    REG(int,b,13);
    REG(int,c,14);
    REG(int,d,15);
    REG(int,edge,24);
    REG(int,origin,25);
    p = LINK(120); KEEP(p);
    q = LINK(124); KEEP(q);
    r = LINK(128); KEEP(r);
    s = LINK(132); KEEP(s);
    GTE_STATUS(26,origin);
    a = p->depth; KEEP(a);
    b = q->depth; KEEP(b);
    c = r->depth; KEEP(c);
    d = s->depth; KEEP(d);
    edge = origin >> 1; KEEP(edge);
    test = (u32)a < (u32)edge; KEEP(test);
    if (!test) goto plane1; /* FAKE(goto): test next plane */
    test = (u32)b < (u32)edge; KEEP(test);
    if (!test) goto plane1; /* FAKE(goto): test next plane */
    test = (u32)c < (u32)edge; KEEP(test);
    if (!test) goto plane1; /* FAKE(goto): test next plane */
    test = (u32)d < (u32)edge; KEEP(test);
    if (!test) goto plane1; /* FAKE(goto): test next plane */
    RETURN();
plane1:
    GTE_STATUS(24,origin);
    halfW = work->width; KEEP(halfW); halfH = work->height; KEEP(halfH);
    origin >>= 16; KEEP(origin);
    halfW >>= 1; KEEP(halfW); halfH >>= 1; KEEP(halfH);
    edge = origin + halfW; KEEP(edge);
    a = ((s16 *)&p->screen)[0]; KEEP(a);
    b = ((s16 *)&q->screen)[0]; KEEP(b);
    c = ((s16 *)&r->screen)[0]; KEEP(c);
    d = ((s16 *)&s->screen)[0]; KEEP(d);
    test = edge < a; KEEP(test);
    if (!test) goto plane2; /* FAKE(goto): test next plane */
    test = edge < b; KEEP(test);
    if (!test) goto plane2; /* FAKE(goto): test next plane */
    test = edge < c; KEEP(test);
    if (!test) goto plane2; /* FAKE(goto): test next plane */
    test = edge < d; KEEP(test);
    if (!test) goto plane2; /* FAKE(goto): test next plane */
    RETURN();
plane2:
    edge = origin - halfW; KEEP(edge);
    test = a < edge; KEEP(test);
    if (!test) goto plane3; /* FAKE(goto): test next plane */
    test = b < edge; KEEP(test);
    if (!test) goto plane3; /* FAKE(goto): test next plane */
    test = c < edge; KEEP(test);
    if (!test) goto plane3; /* FAKE(goto): test next plane */
    test = d < edge; KEEP(test);
    if (!test) goto plane3; /* FAKE(goto): test next plane */
    RETURN();
plane3:
    GTE_STATUS(25,origin);
    a = ((s16 *)&p->screen)[1]; KEEP(a);
    b = ((s16 *)&q->screen)[1]; KEEP(b);
    c = ((s16 *)&r->screen)[1]; KEEP(c);
    d = ((s16 *)&s->screen)[1]; KEEP(d);
    origin >>= 16; KEEP(origin);
    edge = origin + halfH; KEEP(edge);
    test = edge < a; KEEP(test);
    if (!test) goto plane4; /* FAKE(goto): test next plane */
    test = edge < b; KEEP(test);
    if (!test) goto plane4; /* FAKE(goto): test next plane */
    test = edge < c; KEEP(test);
    if (!test) goto plane4; /* FAKE(goto): test next plane */
    test = edge < d; KEEP(test);
    if (!test) goto plane4; /* FAKE(goto): test next plane */
    RETURN();
plane4:
    edge = origin - halfH; KEEP(edge);
    test = a < edge; KEEP(test);
    if (!test) goto plane5; /* FAKE(goto): test next plane */
    test = b < edge; KEEP(test);
    if (!test) goto plane5; /* FAKE(goto): test next plane */
    test = c < edge; KEEP(test);
    if (!test) goto plane5; /* FAKE(goto): test next plane */
    test = d < edge; KEEP(test);
    if (!test) goto plane5; /* FAKE(goto): test next plane */
    RETURN();
plane5:
    a = ((GsCorner *)p)[0].pos.x; KEEP(a);
    b = ((GsCorner *)q)[0].pos.x; KEEP(b);
    c = ((GsCorner *)r)[0].pos.x; KEEP(c);
    d = ((GsCorner *)s)[0].pos.x; KEEP(d);
    ADD(origin,a,c); ADD(edge,d,b);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((GsCorner *)frame)[2].pos.x = edge;
    ((GsCorner *)frame)[1].pos.x = origin;
    ADD(edge,a,b); ADD(origin,d,c); ADD(sum,edge,origin);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin); sum >>= 2; KEEP(sum);
    ((GsCorner *)frame)[0].pos.x = edge;
    ((GsCorner *)frame)[3].pos.x = origin;
    ((GsCorner *)frame)[4].pos.x = sum;
    a = ((GsCorner *)p)[0].pos.y; KEEP(a);
    b = ((GsCorner *)q)[0].pos.y; KEEP(b);
    c = ((GsCorner *)r)[0].pos.y; KEEP(c);
    d = ((GsCorner *)s)[0].pos.y; KEEP(d);
    ADD(origin,a,c); ADD(edge,d,b);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((GsCorner *)frame)[2].pos.y = edge;
    ((GsCorner *)frame)[1].pos.y = origin;
    ADD(edge,a,b); ADD(origin,d,c); ADD(sum,edge,origin);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin); sum >>= 2; KEEP(sum);
    ((GsCorner *)frame)[0].pos.y = edge;
    ((GsCorner *)frame)[3].pos.y = origin;
    ((GsCorner *)frame)[4].pos.y = sum;
    a = ((GsCorner *)p)[0].pos.z; KEEP(a);
    b = ((GsCorner *)q)[0].pos.z; KEEP(b);
    c = ((GsCorner *)r)[0].pos.z; KEEP(c);
    d = ((GsCorner *)s)[0].pos.z; KEEP(d);
    ADD(origin,a,c); ADD(edge,d,b);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((GsCorner *)frame)[2].pos.z = edge;
    ((GsCorner *)frame)[1].pos.z = origin;
    ADD(edge,a,b); ADD(origin,d,c); ADD(sum,edge,origin);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin); sum >>= 2; KEEP(sum);
    ((GsCorner *)frame)[0].pos.z = edge;
    ((GsCorner *)frame)[3].pos.z = origin;
    ((GsCorner *)frame)[4].pos.z = sum;
    GTE_LOAD(0,frame,0); GTE_LOAD(1,frame,4);
    GTE_LOAD(2,frame,24); GTE_LOAD(3,frame,28);
    GTE_LOAD(4,frame,96); GTE_LOAD(5,frame,100);
    a = ((u8 *)p)[8]; KEEP(a);
    GTE_OP("rtpt");
    b = ((u8 *)q)[8]; KEEP(b);
    c = ((u8 *)r)[8]; KEEP(c);
    d = ((u8 *)s)[8]; KEEP(d);
    ADD(origin,a,c); ADD(edge,d,b);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((u8 *)frame)[56] = edge;
    ((u8 *)frame)[32] = origin;
    ADD(edge,a,b); ADD(origin,d,c); ADD(sum,edge,origin);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin); sum >>= 2; KEEP(sum);
    ((u8 *)frame)[8] = edge;
    ((u8 *)frame)[80] = origin;
    ((u8 *)frame)[104] = sum;
    a = ((u8 *)p)[9]; KEEP(a);
    b = ((u8 *)q)[9]; KEEP(b);
    c = ((u8 *)r)[9]; KEEP(c);
    d = ((u8 *)s)[9]; KEEP(d);
    ADD(origin,a,c); ADD(edge,d,b);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((u8 *)frame)[57] = edge;
    ((u8 *)frame)[33] = origin;
    ADD(edge,a,b); ADD(origin,d,c); ADD(sum,edge,origin);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin); sum >>= 2; KEEP(sum);
    ((u8 *)frame)[9] = edge;
    ((u8 *)frame)[81] = origin;
    ((u8 *)frame)[105] = sum;
    GTE_STORE(12,frame,16);
    GTE_STORE(13,frame,40);
    GTE_STORE(14,frame,112);
    GTE_STORE(17,frame,20);
    GTE_STORE(18,frame,44);
    GTE_STORE(19,frame,116);
    GTE_LOAD(0,frame,48); GTE_LOAD(1,frame,52);
    GTE_LOAD(2,frame,72); GTE_LOAD(3,frame,76);
    a = ((u8 *)p)[12]; KEEP(a);
    GTE_OP("rtpt");
    b = ((u8 *)q)[12]; KEEP(b);
    c = ((u8 *)r)[12]; KEEP(c);
    d = ((u8 *)s)[12]; KEEP(d);
    ADD(origin,a,c); ADD(edge,d,b);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((u8 *)frame)[60] = edge;
    ((u8 *)frame)[36] = origin;
    ADD(edge,a,b); ADD(origin,d,c); ADD(sum,edge,origin);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin); sum >>= 2; KEEP(sum);
    ((u8 *)frame)[12] = edge;
    ((u8 *)frame)[84] = origin;
    ((u8 *)frame)[108] = sum;
    a = ((u8 *)p)[13]; KEEP(a);
    b = ((u8 *)q)[13]; KEEP(b);
    c = ((u8 *)r)[13]; KEEP(c);
    d = ((u8 *)s)[13]; KEEP(d);
    ADD(origin,a,c); ADD(edge,d,b);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((u8 *)frame)[61] = edge;
    ((u8 *)frame)[37] = origin;
    ADD(edge,a,b); ADD(origin,d,c); ADD(sum,edge,origin);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin); sum >>= 2; KEEP(sum);
    ((u8 *)frame)[13] = edge;
    ((u8 *)frame)[85] = origin;
    ((u8 *)frame)[109] = sum;
    a = ((u8 *)p)[14]; KEEP(a);
    b = ((u8 *)q)[14]; KEEP(b);
    c = ((u8 *)r)[14]; KEEP(c);
    d = ((u8 *)s)[14]; KEEP(d);
    ADD(origin,a,c); ADD(edge,d,b);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((u8 *)frame)[62] = edge;
    ((u8 *)frame)[38] = origin;
    ADD(edge,a,b); ADD(origin,d,c); ADD(sum,edge,origin);
    edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin); sum >>= 2; KEEP(sum);
    ((u8 *)frame)[14] = edge;
    ((u8 *)frame)[86] = origin;
    ((u8 *)frame)[110] = sum;
    GTE_STORE(12,frame,64);
    GTE_STORE(13,frame,88);
    GTE_STORE(17,frame,68);
    GTE_STORE(18,frame,92);
    a = work->division; KEEP(a); level++; KEEP(level);
    if (a == level) {
        SAVE_LINK();
        p = LINK(120); KEEP(p);
        POINT(q,0);
        POINT(r,24);
        POINT(s,96);
        EMIT4(gsLeafGT4);
        p = LINK(124); KEEP(p);
        POINT(q,48);
        POINT(r,0);
        POINT(s,96);
        EMIT4(gsLeafGT4);
        p = LINK(128); KEEP(p);
        POINT(q,24);
        POINT(r,72);
        POINT(s,96);
        EMIT4(gsLeafGT4);
        p = LINK(132); KEEP(p);
        POINT(q,72);
        POINT(r,48);
        POINT(s,96);
        EMIT4(gsLeafGT4);
        RESTORE_LINK();
        level--; KEEP(level);
    } else {
        frame += 140; KEEP(frame); SAVE_PARENT(136);
        a = (int)LINK(-20); KEEP(a);
        POINT(b,-140);
        POINT(c,-116);
        POINT(d,-44);
        LINK(120) = (GsCorner *)a;
        LINK(124) = (GsCorner *)b;
        LINK(128) = (GsCorner *)c;
        LINK(132) = (GsCorner *)d;
        RECURSE(gsSplitGT4);
        a = (int)LINK(-16); KEEP(a);
        POINT(b,-92);
        POINT(c,-140);
        POINT(d,-44);
        LINK(120) = (GsCorner *)a;
        LINK(124) = (GsCorner *)b;
        LINK(128) = (GsCorner *)c;
        LINK(132) = (GsCorner *)d;
        RECURSE(gsSplitGT4);
        a = (int)LINK(-12); KEEP(a);
        POINT(b,-116);
        POINT(c,-68);
        POINT(d,-44);
        LINK(120) = (GsCorner *)a;
        LINK(124) = (GsCorner *)b;
        LINK(128) = (GsCorner *)c;
        LINK(132) = (GsCorner *)d;
        RECURSE(gsSplitGT4);
        a = (int)LINK(-8); KEEP(a);
        POINT(b,-68);
        POINT(c,-92);
        POINT(d,-44);
        LINK(120) = (GsCorner *)a;
        LINK(124) = (GsCorner *)b;
        LINK(128) = (GsCorner *)c;
        LINK(132) = (GsCorner *)d;
        RECURSE(gsSplitGT4);
        RESTORE_PARENT(136); frame -= 140; KEEP(frame);
        level--; KEEP(level);
    }
    RETURN();
}

/* The leaf returns the advanced cursor in a0. */
void gsLeafGT4(u32 *packet, GsDivideWork *work) {
    REG(u32 *,out,4) = packet;
    REG(GsCorner *,p,8);
    REG(GsCorner *,q,9);
    REG(GsCorner *,r,10);
    REG(GsCorner *,s,11);
    REG(u32,a,12);
    REG(u32,b,13);
    REG(u32,c,14);
    REG(u32,d,15);
    REG(u32,e,24);
    REG(u32,f,25);
    __asm__ volatile("" : "=r"(p), "=r"(q), "=r"(r), "=r"(s)); /* FAKE(asm): incoming corner pointers */
    a = work->clut; KEEP(a); b = *(u16 *)&p->uv; KEEP(b);
    a <<= 16; KEEP(a); b += a; KEEP(b);
    a = work->page; KEEP(a); c = *(u16 *)&q->uv; KEEP(c);
    a <<= 16; KEEP(a); c += a; KEEP(c);
    d = *(u16 *)&r->uv; KEEP(d);
    e = *(u16 *)&s->uv; KEEP(e);
    a = *(s8 *)&work->color.code; KEEP(a);
    out[3] = b;
    out[6] = c;
    out[9] = d;
    out[12] = e;
    ((u8 *)&p->color)[3] = a;
    a = p->screen; KEEP(a);
    b = q->screen; KEEP(b);
    c = r->screen; KEEP(c);
    d = s->screen; KEEP(d);
    out[2] = a;
    out[5] = b;
    out[8] = c;
    out[11] = d;
    a = (u32)work->ot; KEEP(a);
    f = (u32)out << 8; KEEP(f); f >>= 8; KEEP(f);
    e = *(u32 *)a; KEEP(e); *(u32 *)a = f;
    c = 12U << 24; KEEP(c); e |= c; KEEP(e);
    a = p->color; KEEP(a);
    b = q->color; KEEP(b);
    c = r->color; KEEP(c);
    d = s->color; KEEP(d);
    out[1] = a;
    out[4] = b;
    out[7] = c;
    out[10] = d;
    out[0] = e; out += 13; KEEP(out);
}
