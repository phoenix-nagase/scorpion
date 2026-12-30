#include "types.h"

extern int gNormalizeFactor, gNormalizeShift;
extern void *gNormalizeLink;
int gsInverseLength(int, int *, int *);

/* FAKE(asm): issue each product early enough to overlap the third load */
#define R(n,i) register int n __asm__("$" #i)
#define HOLD(n) __asm__ volatile("" : "=r"(n) : "0"(n))
#define MUL(x,y) __asm__ volatile("multu %0,%1" : : "r"(x), "r"(y) : "hi", "lo")
#define LOW(n) __asm__ volatile("mflo %0" : "=r"(n))
#define ADD(z,x,y) __asm__ volatile("add %0,%1,%2" : "=r"(z) : "r"(x), "r"(y))
#define WAIT() __asm__ volatile("nop")

int gsNormalizeVector(int *input, int *output) {
    R(x,8); R(y,9); R(z,10);
    R(xx,11); R(factor,12); R(shift,13);
    R(length,3); R(ret,2); R(arg,4);
    register int *src __asm__("$15"); /* FAKE(asm): preserved by gsInverseLength */
    register int *dest __asm__("$24");
    register int *scalePtr __asm__("$5");
    register int *shiftPtr __asm__("$6");

    x = input[0]; HOLD(x);
    y = input[1]; HOLD(y);
    MUL(x,x);
    z = input[2]; HOLD(z);
    LOW(xx); WAIT(); WAIT();
    MUL(y,y); LOW(factor);
    ADD(xx,xx,factor); WAIT();
    MUL(z,z); LOW(shift);
    ADD(length,xx,shift); WAIT();
    src = input; HOLD(src);
    dest = output; HOLD(dest);
    arg = length; HOLD(arg);
    scalePtr = &gNormalizeFactor; HOLD(scalePtr);
    shiftPtr = &gNormalizeShift; HOLD(shiftPtr);
    /* FAKE(asm): scratch link and private register convention */
    __asm__ volatile("sw $31,%0" : "=m"(gNormalizeLink));
    __asm__ volatile("jal gsInverseLength" : : "r"(arg), "r"(scalePtr), "r"(shiftPtr) : "memory");
    __asm__ volatile("lw $31,%0" : : "m"(gNormalizeLink));
    WAIT();
    factor = gNormalizeFactor; HOLD(factor);
    shift = gNormalizeShift; HOLD(shift);
    x = src[0]; HOLD(x);
    y = src[1]; HOLD(y);
    MUL(x,factor);
    z = src[2]; HOLD(z);
    ret = length; HOLD(ret);
    LOW(x); x >>= shift; HOLD(x); dest[0] = x;
    MUL(y,factor); LOW(y); y >>= shift; HOLD(y); dest[1] = y;
    MUL(z,factor); LOW(z); z >>= shift; HOLD(z); dest[2] = z;
    return ret;
}

int gsNormalizeShort(int *input, short *output) {
    R(x,8); R(y,9); R(z,10);
    R(xx,11); R(factor,12); R(shift,13);
    R(length,3); R(ret,2); R(arg,4);
    register int *src __asm__("$15"); /* FAKE(asm): preserved by gsInverseLength */
    register short *dest __asm__("$24");
    register int *scalePtr __asm__("$5");
    register int *shiftPtr __asm__("$6");

    x = input[0]; HOLD(x);
    y = input[1]; HOLD(y);
    MUL(x,x);
    z = input[2]; HOLD(z);
    LOW(xx); WAIT(); WAIT();
    MUL(y,y); LOW(factor);
    ADD(xx,xx,factor); WAIT();
    MUL(z,z); LOW(shift);
    ADD(length,xx,shift); WAIT();
    src = input; HOLD(src);
    dest = output; HOLD(dest);
    arg = length; HOLD(arg);
    scalePtr = &gNormalizeFactor; HOLD(scalePtr);
    shiftPtr = &gNormalizeShift; HOLD(shiftPtr);
    /* FAKE(asm): scratch link and private register convention */
    __asm__ volatile("sw $31,%0" : "=m"(gNormalizeLink));
    __asm__ volatile("jal gsInverseLength" : : "r"(arg), "r"(scalePtr), "r"(shiftPtr) : "memory");
    __asm__ volatile("lw $31,%0" : : "m"(gNormalizeLink));
    WAIT();
    factor = gNormalizeFactor; HOLD(factor);
    shift = gNormalizeShift; HOLD(shift);
    x = src[0]; HOLD(x);
    y = src[1]; HOLD(y);
    MUL(x,factor);
    z = src[2]; HOLD(z);
    ret = length; HOLD(ret);
    LOW(x); x >>= shift; HOLD(x); dest[0] = x;
    MUL(y,factor); LOW(y); y >>= shift; HOLD(y); dest[1] = y;
    MUL(z,factor); LOW(z); z >>= shift; HOLD(z); dest[2] = z;
    return ret;
}
