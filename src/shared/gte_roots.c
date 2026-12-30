#include "gte_io.h"
extern short gRootTable[], gInverseTable[];

/* FAKE(asm): retain trapping arithmetic and the SDK register layout */
#define R(n,i) register int n __asm__("$" #i)
#define KEEP(n) __asm__ volatile("" : "=r"(n) : "0"(n))
#define SUB(z,x,y) __asm__ volatile("sub %0,%1,%2" : "=r"(z) : "r"(x), "r"(y))
#define BIAS(z,x,i) __asm__ volatile("addi %0,%1," #i : "=r"(z) : "r"(x))
#define CONSTANT(z,i) __asm__ volatile("addiu %0,$0," #i : "=r"(z))

int gsLengthRoot(int value) {
    R(zeros,2); R(limit,1); R(odd,8); R(exponent,9);
    R(even,10); R(delta,11); R(index,12); R(root,13);
    GTE_WRITE(30,value);
    GTE_RUN("nop");
    GTE_READ(31,zeros);
    GTE_OP(".set noat");
    CONSTANT(limit,32);
    if (zeros != limit) {
        GTE_OP(".set at");
        odd = zeros & 1; KEEP(odd);
        CONSTANT(even,-2);
        even = zeros & even; KEEP(even);
        CONSTANT(exponent,31);
        SUB(exponent,exponent,even);
        exponent >>= 1; KEEP(exponent);
        BIAS(delta,even,-24);
        if (delta >= 0) {
            index = value << delta; KEEP(index);
        } else {
            CONSTANT(delta,24);
            SUB(delta,delta,even);
            index = value >> delta; KEEP(index);
        }
        BIAS(index,index,-64);
        index <<= 1; KEEP(index);
        /* FAKE(asm): split the table relocation around the byte offset */
        __asm__ volatile("lui %0,%%hi(gRootTable)" : "=r"(root));
        root += index; KEEP(root);
        /* FAKE(asm): fold low relocation into signed lookup */
        __asm__ volatile("lh %0,%%lo(gRootTable)(%0)" : "=r"(root) : "0"(root));
        GTE_OP("nop");
        root <<= exponent; KEEP(root);
        zeros = (unsigned)root >> 12; KEEP(zeros);
        return zeros;
    }
    CONSTANT(zeros,0);
    return zeros;
}

int gsFixedRoot(int value) {
    R(zeros,2); R(limit,1); R(odd,8); R(exponent,9);
    R(even,10); R(delta,11); R(index,12); R(root,13);
    GTE_WRITE(30,value);
    GTE_RUN("nop");
    GTE_READ(31,zeros);
    GTE_OP(".set noat");
    CONSTANT(limit,32);
    if (zeros != limit) {
        GTE_OP(".set at");
        odd = zeros & 1; KEEP(odd);
        CONSTANT(even,-2);
        even = zeros & even; KEEP(even);
        CONSTANT(exponent,19);
        SUB(exponent,exponent,even);
        exponent >>= 1; KEEP(exponent);
        BIAS(delta,even,-24);
        if (delta >= 0) {
            index = value << delta; KEEP(index);
        } else {
            CONSTANT(delta,24);
            SUB(delta,delta,even);
            index = value >> delta; KEEP(index);
        }
        BIAS(index,index,-64);
        index <<= 1; KEEP(index);
        /* FAKE(asm): split the table relocation around the byte offset */
        __asm__ volatile("lui %0,%%hi(gRootTable)" : "=r"(root));
        root += index; KEEP(root);
        /* FAKE(asm): fold low relocation into signed lookup */
        __asm__ volatile("lh %0,%%lo(gRootTable)(%0)" : "=r"(root) : "0"(root));
        GTE_OP("nop");
        if (exponent >= 0) {
            zeros = root << exponent; KEEP(zeros);
            return zeros;
        }
        /* FAKE(asm): trapping negation */
        __asm__ volatile("sub %0,$0,%0" : "=r"(exponent) : "0"(exponent));
        return (unsigned)root >> exponent;
    }
    CONSTANT(zeros,0);
    return zeros;
}

int gsInverseLength(int value, int *factor, int *shift) {
    R(zeros,2); R(limit,1); R(odd,8); R(exponent,9);
    R(even,10); R(delta,11); R(index,12); R(root,13);
    GTE_WRITE(30,value);
    GTE_RUN("nop");
    GTE_READ(31,zeros);
    GTE_OP(".set noat");
    CONSTANT(limit,32);
    if (zeros != limit && zeros) {
        GTE_OP(".set at");
        odd = zeros & 1; KEEP(odd);
        CONSTANT(even,-2);
        even = zeros & even; KEEP(even);
        CONSTANT(exponent,31);
        SUB(exponent,exponent,even);
        exponent >>= 1; KEEP(exponent);
        BIAS(delta,even,-24);
        if (delta >= 0) {
            index = value << delta; KEEP(index);
        } else {
            CONSTANT(delta,24);
            SUB(delta,delta,even);
            index = value >> delta; KEEP(index);
        }
        BIAS(index,index,-64);
        index <<= 1; KEEP(index);
        /* FAKE(asm): split the table relocation around the byte offset */
        __asm__ volatile("lui %0,%%hi(gInverseTable)" : "=r"(root));
        root += index; KEEP(root);
        /* FAKE(asm): fold low relocation into signed lookup */
        __asm__ volatile("lh %0,%%lo(gInverseTable)(%0)" : "=r"(root) : "0"(root));
        *shift = exponent;
        *factor = root;
        CONSTANT(zeros,1);
        return zeros;
    }
    CONSTANT(zeros,-1);
    return zeros;
}
