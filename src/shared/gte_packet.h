#ifndef GTE_PACKET_H
#define GTE_PACKET_H

#include "gte_io.h"

typedef unsigned U;
typedef struct {
    U pad, base, offset;
} Order;
extern U gGsFlag30;
#define KEEP(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define TWO(x,y) __asm__ volatile("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))
#define DONE() __asm__ volatile("" ::: "memory")
#define INDEX(i) \
    x = in[i]; z = *(unsigned short *)(in+i+1); TWO(x,z); \
    y = x >> 16; KEEP(y); \
    x <<= 16; KEEP(x); x >>= 13; KEEP(x); \
    y <<= 3; KEEP(y); z <<= 3; KEEP(z); \
    x += verts; KEEP(x); y += verts; KEEP(y); z += verts; KEEP(z)


#define UNLIT(i) \
    y = in[i+1]; x = ((unsigned short *)in)[2*i+1]; TWO(y,x); \
    z = y >> 16; KEEP(z); \
    y <<= 16; KEEP(y); y >>= 13; KEEP(y); \
    x <<= 3; KEEP(x); z <<= 3; KEEP(z); \
    x += verts; KEEP(x); y += verts; KEEP(y); z += verts; KEEP(z)

#define GOURAUD(i) \
    x = ((unsigned short *)in)[2*i+1]; y = ((unsigned short *)in)[2*i+3]; \
    z = ((unsigned short *)in)[2*i+5]; THREE(x,y,z); \
    x <<= 3; KEEP(x); y <<= 3; KEEP(y); z <<= 3; KEEP(z); \
    x += verts; KEEP(x); y += verts; KEEP(y); z += verts; KEEP(z)

#define LIT(i) \
    x = in[i]; y = in[i+1]; TWO(x,y); \
    z = x >> 16; KEEP(z); z <<= 3; KEEP(z); z += verts; KEEP(z)

#define THREE(x,y,z) __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z))
#define LOW_VERTEX(dst,packed,base) \
    dst = packed << 16; KEEP(dst); dst >>= 13; KEEP(dst); dst += base; KEEP(dst)
#define HIGH_VERTEX(dst,packed,base) \
    dst = packed >> 16; KEEP(dst); dst <<= 3; KEEP(dst); dst += base; KEEP(dst)
#define LOAD_LIT() LOAD_LIT_VERTICES(); LOW_VERTEX(old,x,normals)
#define LOAD_LIT_VERTICES() \
    GTE_VERTEX(z); \
    LOW_VERTEX(old,y,verts); GTE_LOAD(2,old,0); GTE_LOAD(3,old,4); \
    HIGH_VERTEX(old,y,verts); GTE_LOAD(4,old,0); GTE_LOAD(5,old,4); \
    GTE_RUN("rtpt")

#define PACKET_REGISTERS(dst,n) \
    /* FAKE(asm): preserve SDK register pipeline */ \
    register U *in __asm__("$4") = data; \
    register U *out __asm__(dst) = buf; \
    register int count __asm__(n) = len; \
    register Order *ot __asm__("$25") = table; \
    register U bits __asm__("$15") = shift; \
    register U base __asm__("$8") = ot->base; \
    register U offset __asm__("$9"); \
    register U x __asm__("$10"); \
    register U y __asm__("$11"); \
    register U z __asm__("$12"); \
    register U old __asm__("$13"); \
    register U bucket __asm__("$14"); \
    register int status __asm__("$2"); \
    register U a __asm__("$2"); \
    register U b __asm__("$3"); \
    register U *ret __asm__("$2");

/* Splice the packet into an ordering table, preserving the high byte of
 * the old head and linking the low 24 bits into the new packet. */
#define LINK_PACKET(length) \
    bucket = (bucket - offset) >> bits; \
    bucket &= 65535; KEEP(bucket); \
    bucket = (bucket << 2) + base; KEEP(bucket); \
    old = *(U *)bucket; \
    a = (length) << 24; \
    TWO(old,a); \
    b = old << 8; KEEP(b); \
    b >>= 8; KEEP(b); \
    a |= b; KEEP(a); \
    out[0] = a; DONE(); \
    a = (U)out ^ old; KEEP(a); \
    b = a << 8; KEEP(b); \
    a = b >> 8; KEEP(a); \
    b = a ^ old; KEEP(b); \
    *(U *)bucket = b;

#define RETURN_PACKET() \
    KEEP(out); \
    ret = out; KEEP(ret); \
    return ret;

#define COLOR(reg) \
    y = gGsFlag30; \
    x = in[1]; \
    TWO(y,x); \
    y <<= 25; KEEP(y); \
    x |= y; \
    GTE_WRITE(reg,x);

#define CLIP() \
    GTE_STATUS(31,status); GTE_OP("nop"); \
    if (status < 0) continue; \
    GTE_OP("nclip"); GTE_READ(24,status); GTE_OP("nop"); \
    if (status <= 0) continue

#define START_BATCH(fetch) \
    if (!count) goto finish; \
    TWO(bits,base); \
    offset = ot->offset; KEEP(offset); \
    fetch


#define LOAD_FACE(i) x = in[i]; y = in[i+1]; z = in[i+2]; THREE(x,y,z)

#endif
