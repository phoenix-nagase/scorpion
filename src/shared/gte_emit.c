#include "gte_io.h"

typedef unsigned U;
extern int gGsLightOff, gGsFlag30;

#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define STORE(p,v) do { *(p) = (v); __asm__ volatile("" ::: "memory"); } while (0)
#define ADDRESS(p,b,i) __asm__ volatile("add %0, %1, %2" : "=r"(p) : "r"(b), "r"(i))
#define ADVANCE(p,b,i) __asm__ volatile("addi %0, %1, " #i : "=r"(p) : "r"(b))

#define REGISTERS \
    /* FAKE(asm): retain the SDK packet and lighting registers */ \
    register U *out __asm__("$15"); \
    register U base __asm__("$5") = normals; \
    register U tag __asm__("$6") = depth; \
    register U x __asm__("$8"); \
    register U y __asm__("$9"); \
    register U z __asm__("$10"); \
    register U w __asm__("$11"); \
    register U off __asm__("$24") = gGsLightOff; \
    register U mask __asm__("$1"); \
    register U *next __asm__("$2")

#define NORMAL(p,i) \
    x = face[i]; HOLD(x); \
    x &= 0xffff; HOLD(x); \
    x <<= 3; HOLD(x); \
    ADDRESS(p,base,x)

/* The high byte encodes a packet length or opcode. */
#define HIGH_BYTE(dst,src,code) \
    GTE_OP(".set noat"); \
    mask = 0xffffff; HOLD(mask); \
    dst = src & mask; HOLD(dst); \
    mask = (code) << 24; HOLD(mask); \
    dst |= mask; HOLD(dst); \
    GTE_OP(".set at")

#define SET_TAG(dst,n) \
    HIGH_BYTE(dst,tag,n); \
    STORE(out,dst)

#define GET_UV() \
    y = face[1]; HOLD(y); z = face[2]; HOLD(z); w = face[3]; HOLD(w)
#define PUT_UV(step) \
    out[3] = y; out[3+step] = z; STORE(out+3+2*step,w)

void gsEmitF3(U *face, U normals, U depth, U **cursor) {
    REGISTERS;
    HOLD(off);
    if (!off) {
        NORMAL(base,2);
        GTE_LOAD(6,face,4);
        GTE_VERTEX(base);
        out = *cursor; HOLD(out);
        GTE_OP("nccs");
        SET_TAG(tag,4);
        ADVANCE(next,out,20);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        GTE_READ(22,y); GTE_READ(22,y);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        STORE(cursor,next);
        GTE_OP("nop");
        return;
    } else {
        out = *cursor; HOLD(out);
        SET_TAG(tag,4);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        x <<= 25; HOLD(x);
        y = face[1]; HOLD(y);
        HIGH_BYTE(y,y,0x20);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(next,out,20);
        STORE(cursor,next);
    }
}

void gsEmitFT3(U *face, U normals, U depth, U **cursor) {
    REGISTERS;
    HOLD(off);
    if (!off) {
        NORMAL(base,4);
        x = 0x24808080; GTE_WRITE(6,x);
        GTE_VERTEX(base);
        GTE_OP("nccs");
        out = *cursor; HOLD(out);
        SET_TAG(tag,7);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        GET_UV();
        x <<= 25; HOLD(x);
        PUT_UV(2);
        GTE_READ(22,y); GTE_READ(22,y);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(out,out,32);
        STORE(cursor,out);
        return;
    } else {
        out = *cursor; HOLD(out);
        SET_TAG(tag,7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GET_UV(); PUT_UV(2);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        y = 0x25808080; HOLD(y);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(next,out,32);
        STORE(cursor,next);
    }
}

void gsEmitG3(U *face, U normals, U depth, U **cursor) {
    REGISTERS;
    HOLD(off);
    if (!off) {
        GTE_LOAD(6,face,4);
        NORMAL(w,2);
        GTE_LOAD(0,w,0); GTE_LOAD(1,w,4);
        NORMAL(w,3);
        GTE_LOAD(2,w,0); GTE_LOAD(3,w,4);
        NORMAL(w,4);
        GTE_LOAD(4,w,0); GTE_LOAD(5,w,4);
        GTE_OP("nop");
        GTE_OP("ncct");
        out = *cursor; HOLD(out);
        SET_TAG(x,6);
        ADVANCE(next,out,28);
        STORE(cursor,next);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        GTE_READ(20,y); GTE_READ(20,y);
        GTE_READ(21,z); GTE_READ(22,w);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        out[3] = z; STORE(out+5,w);
        GTE_OP("nop"); GTE_OP("nop");
        return;
    } else {
        out = *cursor; HOLD(out);
        SET_TAG(tag,4);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        y = face[1]; HOLD(y);
        HIGH_BYTE(y,y,0x20);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(next,out,20);
        STORE(cursor,next);
    }
}

void gsEmitGT3(U *face, U normals, U depth, U **cursor) {
    REGISTERS;
    HOLD(off);
    if (!off) {
        x = 0x34808080; GTE_WRITE(6,x);
        NORMAL(w,4);
        GTE_LOAD(0,w,0); GTE_LOAD(1,w,4);
        NORMAL(w,5);
        GTE_LOAD(2,w,0); GTE_LOAD(3,w,4);
        NORMAL(w,6);
        GTE_LOAD(4,w,0); GTE_LOAD(5,w,4);
        GTE_OP("ncct");
        out = *cursor; HOLD(out);
        SET_TAG(x,9);
        GET_UV(); PUT_UV(3);
        ADVANCE(next,out,40);
        STORE(cursor,next);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        GTE_READ(20,y); GTE_READ(20,y);
        GTE_READ(21,z); GTE_READ(22,w);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,20);
        GTE_STORE(14,out,32);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        out[4] = z; STORE(out+7,w);
        /* The unlit path begins with a harmless cursor reload in this return slot. */
        GTE_OP(".set\tnoreorder");
        return;
    } else {
        out = *cursor; HOLD(out);
        GTE_OP(".set\treorder");
        SET_TAG(tag,7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GET_UV(); PUT_UV(2);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        y = 0x25808080; HOLD(y);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(next,out,32);
        STORE(cursor,next);
    }
}

void gsEmitFogF3(U *face, U normals, U depth, U **cursor) {
    REGISTERS;
    HOLD(off);
    if (!off) {
        NORMAL(base,2);
        GTE_LOAD(6,face,4);
        GTE_VERTEX(base);
        GTE_OP("ncds");
        out = *cursor; HOLD(out);
        SET_TAG(tag,4);
        ADVANCE(next,out,20);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        GTE_READ(22,y); GTE_READ(22,y);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        STORE(cursor,next);
        /* The unlit path begins with a harmless cursor reload in this return slot. */
        GTE_OP(".set\tnoreorder");
        return;
    } else {
        out = *cursor; HOLD(out);
        GTE_OP(".set\treorder");
        SET_TAG(tag,4);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        y = face[1]; HOLD(y);
        HIGH_BYTE(y,y,0x20);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(next,out,20);
        STORE(cursor,next);
    }
}

void gsEmitFogFT3(U *face, U normals, U depth, U **cursor) {
    REGISTERS;
    HOLD(off);
    if (!off) {
        NORMAL(base,4);
        x = 0x24808080; GTE_WRITE(6,x);
        GTE_VERTEX(base);
        GTE_OP("ncds");
        out = *cursor; HOLD(out);
        SET_TAG(tag,7);
        GET_UV(); PUT_UV(2);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        GTE_READ(22,y); GTE_READ(22,y);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(out,out,32);
        STORE(cursor,out);
        return;
    } else {
        out = *cursor; HOLD(out);
        SET_TAG(tag,7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GET_UV(); PUT_UV(2);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        y = 0x25808080; HOLD(y);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(next,out,32);
        STORE(cursor,next);
    }
}

void gsEmitFogG3(U *face, U normals, U depth, U **cursor) {
    REGISTERS;
    HOLD(off);
    if (!off) {
        GTE_LOAD(6,face,4);
        NORMAL(w,2);
        GTE_LOAD(0,w,0); GTE_LOAD(1,w,4);
        NORMAL(w,3);
        GTE_LOAD(2,w,0); GTE_LOAD(3,w,4);
        NORMAL(w,4);
        GTE_LOAD(4,w,0); GTE_LOAD(5,w,4);
        GTE_OP("ncdt");
        out = *cursor; HOLD(out);
        SET_TAG(x,6);
        ADVANCE(next,out,28);
        STORE(cursor,next);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        GTE_READ(20,y); GTE_READ(20,y);
        GTE_READ(21,z); GTE_READ(22,w);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        out[3] = z; STORE(out+5,w);
        return;
    } else {
        out = *cursor; HOLD(out);
        SET_TAG(tag,4);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,12);
        GTE_STORE(14,out,16);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        y = face[1]; HOLD(y);
        HIGH_BYTE(y,y,0x20);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(next,out,20);
        STORE(cursor,next);
    }
}

void gsEmitFogGT3(U *face, U normals, U depth, U **cursor) {
    REGISTERS;
    HOLD(off);
    if (!off) {
        x = 0x34808080; GTE_WRITE(6,x);
        NORMAL(w,4);
        GTE_LOAD(0,w,0); GTE_LOAD(1,w,4);
        NORMAL(w,5);
        GTE_LOAD(2,w,0); GTE_LOAD(3,w,4);
        NORMAL(w,6);
        GTE_LOAD(4,w,0); GTE_LOAD(5,w,4);
        GTE_OP("ncdt");
        out = *cursor; HOLD(out);
        SET_TAG(x,9);
        GET_UV(); PUT_UV(3);
        ADVANCE(next,out,40);
        STORE(cursor,next);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        GTE_READ(20,y); GTE_READ(20,y);
        GTE_READ(21,z); GTE_READ(22,w);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,20);
        GTE_STORE(14,out,32);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        out[4] = z; STORE(out+7,w);
        /* The unlit path begins with a harmless cursor reload in this return slot. */
        GTE_OP(".set\tnoreorder");
        return;
    } else {
        out = *cursor; HOLD(out);
        GTE_OP(".set\treorder");
        SET_TAG(tag,7);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GET_UV(); PUT_UV(2);
        x = gGsFlag30; HOLD(x);
        GTE_OP("nop");
        y = 0x25808080; HOLD(y);
        x <<= 25; HOLD(x);
        y |= x; HOLD(y);
        STORE(out+1,y);
        ADVANCE(next,out,32);
        STORE(cursor,next);
    }
}
