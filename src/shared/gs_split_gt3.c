#include "gs_split.h"

u8 *gsSplitGT3(u8 *packet, GsDivideWork *config, int depth, GsCorner *scratch) {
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
    REG(int,a,12);
    REG(int,b,13);
    REG(int,c,14);
    REG(int,d,15);
    REG(int,edge,24);
    REG(int,origin,25);
    p = LINK(72); KEEP(p);
    q = LINK(76); KEEP(q);
    r = LINK(80); KEEP(r);
    GTE_STATUS(26,origin);
    a = p->depth; KEEP(a);
    b = q->depth; KEEP(b);
    c = r->depth; KEEP(c);
    edge = origin >> 1; KEEP(edge);
    test = (u32)a < (u32)edge; KEEP(test);
    if (!test) goto plane1; /* FAKE(goto): test next plane */
    test = (u32)b < (u32)edge; KEEP(test);
    if (!test) goto plane1; /* FAKE(goto): test next plane */
    test = (u32)c < (u32)edge; KEEP(test);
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
    test = edge < a; KEEP(test);
    if (!test) goto plane2; /* FAKE(goto): test next plane */
    test = edge < b; KEEP(test);
    if (!test) goto plane2; /* FAKE(goto): test next plane */
    test = edge < c; KEEP(test);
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
    RETURN();
plane3:
    GTE_STATUS(25,origin);
    a = ((s16 *)&p->screen)[1]; KEEP(a);
    b = ((s16 *)&q->screen)[1]; KEEP(b);
    c = ((s16 *)&r->screen)[1]; KEEP(c);
    origin >>= 16; KEEP(origin);
    edge = origin + halfH; KEEP(edge);
    test = edge < a; KEEP(test);
    if (!test) goto plane4; /* FAKE(goto): test next plane */
    test = edge < b; KEEP(test);
    if (!test) goto plane4; /* FAKE(goto): test next plane */
    test = edge < c; KEEP(test);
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
    RETURN();
plane5:
    a = p->pos.x; KEEP(a);
    b = q->pos.x; KEEP(b);
    c = r->pos.x; KEEP(c);
    ADD(d,a,b); ADD(edge,b,c); ADD(origin,c,a);
    d >>= 1; KEEP(d); edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((GsCorner *)frame)[0].pos.x = d;
    ((GsCorner *)frame)[1].pos.x = edge;
    ((GsCorner *)frame)[2].pos.x = origin;
    a = p->pos.y; KEEP(a);
    b = q->pos.y; KEEP(b);
    c = r->pos.y; KEEP(c);
    ADD(d,a,b); ADD(edge,b,c); ADD(origin,c,a);
    d >>= 1; KEEP(d); edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((GsCorner *)frame)[0].pos.y = d;
    ((GsCorner *)frame)[1].pos.y = edge;
    ((GsCorner *)frame)[2].pos.y = origin;
    a = p->pos.z; KEEP(a);
    b = q->pos.z; KEEP(b);
    c = r->pos.z; KEEP(c);
    ADD(d,a,b); ADD(edge,b,c); ADD(origin,c,a);
    d >>= 1; KEEP(d); edge >>= 1; KEEP(edge); origin >>= 1; KEEP(origin);
    ((GsCorner *)frame)[0].pos.z = d;
    ((GsCorner *)frame)[1].pos.z = edge;
    ((GsCorner *)frame)[2].pos.z = origin;
    GTE_LOAD(0,frame,0); GTE_LOAD(1,frame,4);
    GTE_LOAD(2,frame,24); GTE_LOAD(3,frame,28);
    GTE_LOAD(4,frame,48); GTE_LOAD(5,frame,52);
    a = ((u8 *)p)[8]; KEEP(a);
    b = ((u8 *)q)[8]; KEEP(b);
    c = ((u8 *)r)[8]; KEEP(c);
    d = a + b; KEEP(d); edge = b + c; KEEP(edge); origin = c + a; KEEP(origin);
    d = (u32)d >> 1; KEEP(d);
    edge = (u32)edge >> 1; KEEP(edge);
    origin = (u32)origin >> 1; KEEP(origin);
    ((u8 *)frame)[8] = d;
    ((u8 *)frame)[32] = edge;
    ((u8 *)frame)[56] = origin;
    GTE_OP("rtpt");
    a = ((u8 *)p)[9]; KEEP(a);
    b = ((u8 *)q)[9]; KEEP(b);
    c = ((u8 *)r)[9]; KEEP(c);
    d = a + b; KEEP(d); edge = b + c; KEEP(edge); origin = c + a; KEEP(origin);
    d = (u32)d >> 1; KEEP(d);
    edge = (u32)edge >> 1; KEEP(edge);
    origin = (u32)origin >> 1; KEEP(origin);
    ((u8 *)frame)[9] = d;
    ((u8 *)frame)[33] = edge;
    ((u8 *)frame)[57] = origin;
    a = ((u8 *)p)[12]; KEEP(a);
    b = ((u8 *)q)[12]; KEEP(b);
    c = ((u8 *)r)[12]; KEEP(c);
    d = a + b; KEEP(d); edge = b + c; KEEP(edge); origin = c + a; KEEP(origin);
    d = (u32)d >> 1; KEEP(d);
    edge = (u32)edge >> 1; KEEP(edge);
    origin = (u32)origin >> 1; KEEP(origin);
    ((u8 *)frame)[12] = d;
    ((u8 *)frame)[36] = edge;
    ((u8 *)frame)[60] = origin;
    a = ((u8 *)p)[13]; KEEP(a);
    b = ((u8 *)q)[13]; KEEP(b);
    c = ((u8 *)r)[13]; KEEP(c);
    d = a + b; KEEP(d); edge = b + c; KEEP(edge); origin = c + a; KEEP(origin);
    d = (u32)d >> 1; KEEP(d);
    edge = (u32)edge >> 1; KEEP(edge);
    origin = (u32)origin >> 1; KEEP(origin);
    ((u8 *)frame)[13] = d;
    ((u8 *)frame)[37] = edge;
    ((u8 *)frame)[61] = origin;
    a = ((u8 *)p)[14]; KEEP(a);
    b = ((u8 *)q)[14]; KEEP(b);
    c = ((u8 *)r)[14]; KEEP(c);
    d = a + b; KEEP(d); edge = b + c; KEEP(edge); origin = c + a; KEEP(origin);
    d = (u32)d >> 1; KEEP(d);
    edge = (u32)edge >> 1; KEEP(edge);
    origin = (u32)origin >> 1; KEEP(origin);
    ((u8 *)frame)[14] = d;
    ((u8 *)frame)[38] = edge;
    ((u8 *)frame)[62] = origin;
    a = work->division; KEEP(a); level++; KEEP(level);
    if (a == level) {
        GTE_STORE(12,frame,16);
        GTE_STORE(13,frame,40);
        GTE_STORE(14,frame,64);
        SAVE_LINK();
        p = LINK(76); KEEP(p);
        POINT(q,24);
        POINT(r,0);
        EMIT3(gsLeafGT3);
        POINT(p,0);
        POINT(q,24);
        POINT(r,48);
        EMIT3(gsLeafGT3);
        p = LINK(72); KEEP(p);
        POINT(q,0);
        POINT(r,48);
        EMIT3(gsLeafGT3);
        p = LINK(80); KEEP(p);
        POINT(q,48);
        POINT(r,24);
        EMIT3(gsLeafGT3);
        RESTORE_LINK();
        level--; KEEP(level);
    } else {
        GTE_STORE(17,frame,20);
        GTE_STORE(18,frame,44);
        GTE_STORE(19,frame,68);
        GTE_STORE(12,frame,16);
        GTE_STORE(13,frame,40);
        GTE_STORE(14,frame,64);
        frame += 88; KEEP(frame); SAVE_PARENT(84);
        a = (int)LINK(-16); KEEP(a);
        POINT(b,-88);
        POINT(c,-40);
        LINK(72) = (GsCorner *)a;
        LINK(76) = (GsCorner *)b;
        LINK(80) = (GsCorner *)c;
        RECURSE(gsSplitGT3);
        a = (int)LINK(-12); KEEP(a);
        POINT(b,-64);
        POINT(c,-88);
        LINK(72) = (GsCorner *)a;
        LINK(76) = (GsCorner *)b;
        LINK(80) = (GsCorner *)c;
        RECURSE(gsSplitGT3);
        a = (int)LINK(-8); KEEP(a);
        POINT(b,-40);
        POINT(c,-64);
        LINK(72) = (GsCorner *)a;
        LINK(76) = (GsCorner *)b;
        LINK(80) = (GsCorner *)c;
        RECURSE(gsSplitGT3);
        POINT(a,-88);
        POINT(b,-64);
        POINT(c,-40);
        LINK(72) = (GsCorner *)a;
        LINK(76) = (GsCorner *)b;
        LINK(80) = (GsCorner *)c;
        RECURSE(gsSplitGT3);
        RESTORE_PARENT(84); frame -= 88; KEEP(frame);
        level--; KEEP(level);
    }
    RETURN();
}

/* The leaf returns the advanced cursor in a0. */
void gsLeafGT3(u32 *packet, GsDivideWork *work) {
    REG(u32 *,out,4) = packet;
    REG(GsCorner *,p,8);
    REG(GsCorner *,q,9);
    REG(GsCorner *,r,10);
    REG(u32,a,12);
    REG(u32,b,13);
    REG(u32,c,14);
    REG(u32,d,15);
    REG(u32,e,24);
    REG(u32,f,25);
    __asm__ volatile("" : "=r"(p), "=r"(q), "=r"(r)); /* FAKE(asm): incoming corner pointers */
    a = work->clut; KEEP(a); b = *(u16 *)&p->uv; KEEP(b);
    a <<= 16; KEEP(a); b += a; KEEP(b);
    a = work->page; KEEP(a); c = *(u16 *)&q->uv; KEEP(c);
    a <<= 16; KEEP(a); c += a; KEEP(c);
    d = *(u16 *)&r->uv; KEEP(d);
    a = *(s8 *)&work->color.code; KEEP(a);
    out[3] = b;
    out[6] = c;
    out[9] = d;
    ((u8 *)&p->color)[3] = a;
    a = p->screen; KEEP(a);
    b = q->screen; KEEP(b);
    c = r->screen; KEEP(c);
    out[2] = a;
    out[5] = b;
    out[8] = c;
    a = (u32)work->ot; KEEP(a);
    f = (u32)out << 8; KEEP(f); f >>= 8; KEEP(f);
    e = *(u32 *)a; KEEP(e); *(u32 *)a = f;
    c = 9U << 24; KEEP(c); e |= c; KEEP(e);
    a = p->color; KEEP(a);
    b = q->color; KEEP(b);
    c = r->color; KEEP(c);
    out[1] = a;
    out[4] = b;
    out[7] = c;
    out[0] = e; out += 10; KEEP(out);
}
