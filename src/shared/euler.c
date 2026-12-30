typedef short Half;
extern int gAxisSinCos[];

#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define HOLD3(x,y,z) __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z))

#define HOLD2(x,y) __asm__ volatile("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))


/* The SDK pipelines loads between the unsigned product and the read of LO. */
#define MULT(a,b) __asm__ volatile("multu %0, %1" : : "r"(a), "r"(b) : "hi", "lo")
#define LOW(a) __asm__ volatile("mflo %0" : "=r"(a))

/* Materialize the table address in the destination register. */
#define LOOKUP(pair, index) __asm__ volatile("lui %0, %%hi(gAxisSinCos)\n\taddu %0, %0, %1\n\tlw %0, %%lo(gAxisSinCos)(%0)" : "=&r"(pair) : "r"(index) : "memory")
#define WAIT() __asm__ volatile("nop")
#define READY(x) __asm__ volatile("" : : "r"(x) : "memory")
/* Both paths of this redundant sign test land after the delay slot. */
#define WRAP(angle) __asm__ volatile(".set\tnoreorder\n\tbgez %0, 1f\n\tandi %0, %0, 4095\n1:" : "=r"(angle) : "0"(angle))

/* Evaluate each rotation in Q12. The SDK truncates each product before
 * addition. A store in the first multiply slot overlaps the previous result. */
#define PRODUCT(a,b,result,temp) \
    MULT(a,b); WAIT(); WAIT(); LOW(temp); \
    result = temp >> 12; HOLD(result)

#define PRODUCT_STORE(a,b,result,temp,i,prev) \
    MULT(a,b); m[i] = prev; READY(prev); WAIT(); LOW(temp); \
    result = temp >> 12; HOLD(result)

Half *buildViewRotation(const Half *angles, Half *matrix) {
    /* FAKE(asm): preserve the order of the SDK multiply pipeline */
    register Half *ret __asm__("$2");
    register Half *m __asm__("$5") = matrix;
    register int cx __asm__("$8");
    register int cy __asm__("$9");
    register int cz __asm__("$10");
    register int sx __asm__("$11");
    register int sy __asm__("$12");
    register int sz __asm__("$13");
    register int t __asm__("$14");
    register int a __asm__("$15");
    register int u __asm__("$24");
    register int v __asm__("$25");
    a = angles[0];
    HOLD(a);
    ret = m;
    HOLD(ret);
    v = a & 4095;
    if (a < 0) {
        a = -a;
        WRAP(a);
        u = a << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        u >>= 16; HOLD(u);
        sx = -u;
        cx = v >> 16;
    } else {
        HOLD(v);
        u = v << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        sx = u >> 16;
        HOLD(v);
        cx = v >> 16;
        HOLD(cx);
    }
    HOLD2(cx,sx);
    a = angles[1];
    HOLD(a);
    v = a & 4095;
    if (a < 0) {
        a = -a;
        WRAP(a);
        u = a << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        sy = v << 16; HOLD(sy);
        sy >>= 16; HOLD(sy);
        t = -sy;
        cy = v >> 16;
    } else {
        HOLD(v);
        u = v << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        t = v << 16; HOLD(t);
        t >>= 16; HOLD(t); sy = -t;
        HOLD(v);
        cy = v >> 16;
        HOLD(cy);
    }
    HOLD2(cy,sy);
    MULT(cy, sx);
    a = angles[2];
    HOLD(a);
    m[2] = t;
    READY(t);
    LOW(u);
    v = -u; HOLD(v);
    t = v >> 12; HOLD(t);
    MULT(cy, cx);
    m[5] = t;
    READY(t);
    v = a & 4095;
    if (a < 0) {
        LOW(u);
        t = u >> 12;
        m[8] = t; READY(t);
        a = -a;
        WRAP(a);
        u = a << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        u >>= 16; HOLD(u);
        sz = -u;
        cz = v >> 16;
    } else {
        LOW(a);
        t = a >> 12;
        m[8] = t; READY(t);
        HOLD(v);
        u = v << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        sz = u >> 16;
        HOLD(v);
        cz = v >> 16;
        HOLD(cz);
    }
    HOLD2(cz,sz);
    PRODUCT(cz, cy, t, a);
    m[0] = t; READY(t);
    MULT(sz, cy); WAIT(); WAIT(); LOW(a);
    t = -a; HOLD(t);
    a = t >> 12; HOLD(a);
    PRODUCT_STORE(cz,sy, u, a, 1, a); WAIT();
    PRODUCT(u,sx, t, a); WAIT();
    PRODUCT(sz,cx, v, a);
    a = v - t; HOLD(a);
    PRODUCT_STORE(u,cx, a, t, 3, a); WAIT();
    PRODUCT(sz,sx, v, t);
    t = v + a; HOLD(t);
    PRODUCT_STORE(sz,sy, u, a, 6, t); WAIT();
    PRODUCT(u,sx, t, a); WAIT();
    PRODUCT(cz,cx, v, a);
    a = v + t; HOLD(a);
    PRODUCT_STORE(u,cx, a, t, 4, a); WAIT();
    PRODUCT(cz,sx, v, t);
    t = v - a; HOLD(t);
    m[7] = t; READY(t);
    return ret;
}

Half *buildObjectRotation(const Half *angles, Half *matrix) {
    /* FAKE(asm): preserve the order of the SDK multiply pipeline */
    register Half *ret __asm__("$2");
    register Half *m __asm__("$5") = matrix;
    register int cx __asm__("$8");
    register int cy __asm__("$9");
    register int cz __asm__("$10");
    register int sx __asm__("$11");
    register int sy __asm__("$12");
    register int sz __asm__("$13");
    register int t __asm__("$14");
    register int a __asm__("$15");
    register int u __asm__("$24");
    register int v __asm__("$25");
    a = angles[0];
    HOLD(a);
    ret = m;
    HOLD(ret);
    v = a & 4095;
    if (a < 0) {
        a = -a;
        WRAP(a);
        u = a << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        t = v << 16; HOLD(t);
        t >>= 16; HOLD(t);
        sx = -t;
        cx = v >> 16;
    } else {
        HOLD(v);
        u = v << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        sx = u >> 16;
        HOLD(sx); t = -sx;
        HOLD(v);
        cx = v >> 16;
        HOLD(cx);
    }
    HOLD2(cx,sx);
    a = angles[1];
    HOLD(a);
    v = a & 4095;
    if (a < 0) {
        a = -a;
        WRAP(a);
        u = a << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        u >>= 16; HOLD(u);
        sy = -u;
        cy = v >> 16;
    } else {
        HOLD(v);
        u = v << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        sy = u >> 16;
        HOLD(v);
        cy = v >> 16;
        HOLD(cy);
    }
    HOLD2(cy,sy);
    MULT(sy, cx);
    a = angles[2];
    HOLD(a);
    m[5] = t;
    READY(t);
    LOW(u);
    t = u >> 12; HOLD(t); WAIT();
    MULT(cy, cx);
    m[2] = t;
    READY(t);
    v = a & 4095;
    if (a < 0) {
        LOW(u);
        t = u >> 12;
        m[8] = t; READY(t);
        a = -a;
        WRAP(a);
        u = a << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        u >>= 16; HOLD(u);
        sz = -u;
        cz = v >> 16;
    } else {
        LOW(a);
        t = a >> 12;
        m[8] = t; READY(t);
        HOLD(v);
        u = v << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        sz = u >> 16;
        HOLD(v);
        cz = v >> 16;
        HOLD(cz);
    }
    HOLD2(cz,sz);
    PRODUCT(sz, cx, t, a);
    m[3] = t; READY(t);
    PRODUCT(cz, cx, t, a); WAIT();
    PRODUCT_STORE(sy,sx, u, a, 4, t); WAIT();
    PRODUCT(u,sz, t, a); WAIT();
    PRODUCT(cy,cz, v, a);
    a = v + t; HOLD(a);
    PRODUCT_STORE(cy,sz, v, t, 0, a);
    a = -v; HOLD(a);
    PRODUCT(u,cz, v, t);
    t = a + v; HOLD(t);
    PRODUCT_STORE(cy,sx, u, a, 1, t); WAIT();
    PRODUCT(u,cz, t, a); WAIT();
    PRODUCT(sy,sz, v, a);
    a = v + t; HOLD(a);
    PRODUCT_STORE(sy,cz, v, t, 7, a);
    a = -v; HOLD(a);
    PRODUCT(u,sz, v, t);
    t = a + v; HOLD(t);
    m[6] = t; READY(t);
    return ret;
}

Half *rotationZYX(const Half *angles, Half *matrix) {
    /* FAKE(asm): preserve the order of the SDK multiply pipeline */
    register Half *ret __asm__("$2");
    register Half *m __asm__("$5") = matrix;
    register int cx __asm__("$8");
    register int cy __asm__("$9");
    register int cz __asm__("$10");
    register int sx __asm__("$11");
    register int sy __asm__("$12");
    register int sz __asm__("$13");
    register int t __asm__("$14");
    register int a __asm__("$15");
    register int u __asm__("$24");
    register int v __asm__("$25");
    a = angles[0];
    HOLD(a);
    ret = m;
    HOLD(ret);
    v = a & 4095;
    if (a < 0) {
        a = -a;
        WRAP(a);
        u = a << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        t = v << 16; HOLD(t);
        t >>= 16; HOLD(t);
        sx = -t;
        cx = v >> 16;
    } else {
        HOLD(v);
        u = v << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        sx = u >> 16;
        HOLD(v);
        cx = v >> 16;
        HOLD(cx);
    }
    HOLD2(cx,sx);
    a = angles[1];
    HOLD(a);
    v = a & 4095;
    if (a < 0) {
        a = -a;
        WRAP(a);
        u = a << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        t = v << 16; HOLD(t);
        t >>= 16; HOLD(t);
        sy = -t;
        cy = v >> 16;
    } else {
        HOLD(v);
        u = v << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        t = v << 16; HOLD(t);
        sy = t >> 16;
        HOLD(sy); t = -sy;
        HOLD(v);
        cy = v >> 16;
        HOLD(cy);
    }
    HOLD2(cy,sy);
    MULT(sx, cy);
    a = angles[2];
    HOLD(a);
    m[6] = t;
    READY(t);
    LOW(u);
    t = u >> 12; HOLD(t); WAIT();
    MULT(cx, cy);
    m[7] = t;
    READY(t);
    v = a & 4095;
    if (a < 0) {
        LOW(u);
        t = u >> 12;
        m[8] = t; READY(t);
        a = -a;
        WRAP(a);
        u = a << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        u >>= 16; HOLD(u);
        sz = -u;
        cz = v >> 16;
    } else {
        LOW(a);
        t = a >> 12;
        m[8] = t; READY(t);
        HOLD(v);
        u = v << 2; HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16; HOLD(u);
        sz = u >> 16;
        HOLD(v);
        cz = v >> 16;
        HOLD(cz);
    }
    HOLD2(cz,sz);
    PRODUCT(cy, cz, t, a);
    m[0] = t; READY(t);
    PRODUCT(sz, cy, t, a); WAIT();
    PRODUCT_STORE(sx,sy, u, a, 3, t); WAIT();
    PRODUCT(u,cz, t, a); WAIT();
    PRODUCT(sz,cx, v, a);
    a = t - v; HOLD(a);
    PRODUCT_STORE(cx,cz, a, t, 1, a); WAIT();
    PRODUCT(u,sz, v, t);
    t = v + a; HOLD(t);
    PRODUCT_STORE(sy,cx, u, a, 4, t); WAIT();
    PRODUCT(u,cz, t, a); WAIT();
    PRODUCT(sx,sz, v, a);
    a = t + v; HOLD(a);
    PRODUCT_STORE(sx,cz, a, t, 2, a); WAIT();
    PRODUCT(u,sz, v, t);
    t = v - a; HOLD(t);
    m[5] = t; READY(t);
    return ret;
}

#define SECOND(factor, value, op) \
    MULT(factor, value); \
    WAIT(); WAIT(); \
    LOW(v); \
    v = u op v; HOLD(v); \
    u = v >> 12; HOLD(u)

#define STORE_AND_START(index, factor, value) \
    MULT(factor, value); \
    m[index] = u; READY(u); \
    WAIT(); \
    LOW(u); \
    WAIT(); WAIT()

Half *rotateAxisX(int angle, Half *matrix) {
    /* FAKE(asm): preserve the register pipeline for the six matrix elements */
    register Half *ret __asm__("$2");
    register Half *m __asm__("$5") = matrix;
    register int c __asm__("$8");
    register int s __asm__("$9");
    register int a __asm__("$10");
    register int b __asm__("$11");
    register int c2 __asm__("$12");
    register int d __asm__("$13");
    register int e __asm__("$14");
    register int f __asm__("$15");
    register int u __asm__("$24");
    register int v __asm__("$25");

    f = angle;
    HOLD(f);
    ret = m;
    HOLD(ret);
    v = f & 4095;
    if (f < 0) {
        f = -f;
        WRAP(f);
        u = f << 2;
        HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        e = v << 16;
        HOLD(e);
        e >>= 16; HOLD(e); s = -e;
        c = v >> 16;
    } else {
        HOLD(v);
        u = v << 2;
        HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16;
        HOLD(u);
        s = u >> 16;
        HOLD(v);
        c = v >> 16;
        HOLD(c);
    }
    HOLD2(c,s);
    a = m[3];
    d = m[6];
    HOLD2(a,d);
    MULT(c, a);
    b = m[4];
    e = m[7];
    HOLD2(b,e);
    LOW(u);
    c2 = m[5];
    f = m[8];
    HOLD2(c2,f);
    SECOND(s, d, -);
    STORE_AND_START(3, c, b);
    SECOND(s, e, -);
    STORE_AND_START(4, c, c2);
    SECOND(s, f, -);
    STORE_AND_START(5, s, a);
    SECOND(c, d, +);
    STORE_AND_START(6, s, b);
    SECOND(c, e, +);
    STORE_AND_START(7, s, c2);
    SECOND(c, f, +);
    m[8] = u;
    READY(u);
    return ret;
}

Half *rotateAxisY(int angle, Half *matrix) {
    /* FAKE(asm): preserve the register pipeline for the six matrix elements */
    register Half *ret __asm__("$2");
    register Half *m __asm__("$5") = matrix;
    register int c __asm__("$8");
    register int s __asm__("$9");
    register int a __asm__("$10");
    register int b __asm__("$11");
    register int c2 __asm__("$12");
    register int d __asm__("$13");
    register int e __asm__("$14");
    register int f __asm__("$15");
    register int u __asm__("$24");
    register int v __asm__("$25");

    f = angle;
    HOLD(f);
    ret = m;
    HOLD(ret);
    v = f & 4095;
    if (f < 0) {
        f = -f;
        WRAP(f);
        u = f << 2;
        HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        e = v << 16;
        HOLD(e);
        s = e >> 16;
        c = v >> 16;
    } else {
        HOLD(v);
        u = v << 2;
        HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16;
        HOLD(u);
        f = u >> 16; HOLD(f); s = -f;
        HOLD(v);
        c = v >> 16;
        HOLD(c);
    }
    HOLD2(c,s);
    a = m[0];
    d = m[6];
    HOLD2(a,d);
    MULT(c, a);
    b = m[1];
    e = m[7];
    HOLD2(b,e);
    LOW(u);
    c2 = m[2];
    f = m[8];
    HOLD2(c2,f);
    SECOND(s, d, -);
    STORE_AND_START(0, c, b);
    SECOND(s, e, -);
    STORE_AND_START(1, c, c2);
    SECOND(s, f, -);
    STORE_AND_START(2, s, a);
    SECOND(c, d, +);
    STORE_AND_START(6, s, b);
    SECOND(c, e, +);
    STORE_AND_START(7, s, c2);
    SECOND(c, f, +);
    m[8] = u;
    READY(u);
    return ret;
}

Half *rotateAxisZ(int angle, Half *matrix) {
    /* FAKE(asm): preserve the register pipeline for the six matrix elements */
    register Half *ret __asm__("$2");
    register Half *m __asm__("$5") = matrix;
    register int c __asm__("$8");
    register int s __asm__("$9");
    register int a __asm__("$10");
    register int b __asm__("$11");
    register int c2 __asm__("$12");
    register int d __asm__("$13");
    register int e __asm__("$14");
    register int f __asm__("$15");
    register int u __asm__("$24");
    register int v __asm__("$25");

    f = angle;
    HOLD(f);
    ret = m;
    HOLD(ret);
    v = f & 4095;
    if (f < 0) {
        f = -f;
        WRAP(f);
        u = f << 2;
        HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        e = v << 16;
        HOLD(e);
        e >>= 16; HOLD(e); s = -e;
        c = v >> 16;
    } else {
        HOLD(v);
        u = v << 2;
        HOLD(u);
        LOOKUP(v,u);
        HOLD(v);
        u = v << 16;
        HOLD(u);
        s = u >> 16;
        HOLD(v);
        c = v >> 16;
        HOLD(c);
    }
    HOLD2(c,s);
    a = m[0];
    d = m[3];
    HOLD2(a,d);
    MULT(c, a);
    b = m[1];
    e = m[4];
    HOLD2(b,e);
    LOW(u);
    c2 = m[2];
    f = m[5];
    HOLD2(c2,f);
    SECOND(s, d, -);
    STORE_AND_START(0, c, b);
    SECOND(s, e, -);
    STORE_AND_START(1, c, c2);
    SECOND(s, f, -);
    STORE_AND_START(2, s, a);
    SECOND(c, d, +);
    STORE_AND_START(3, s, b);
    SECOND(c, e, +);
    STORE_AND_START(4, s, c2);
    SECOND(c, f, +);
    m[5] = u;
    READY(u);
    return ret;
}
