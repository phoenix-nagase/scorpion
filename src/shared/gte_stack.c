#include "gte_io.h"

extern int gMatrixDepth;
extern int gMatrixStack[];
extern void *gMatrixLink;
extern char gMatrixOverflow[], gMatrixUnderflow[];

/* FAKE(asm): these stack operations save the return address in scratch
 * memory for diagnostics, leaving the CPU stack unchanged. */
#define KEEP(n) __asm__ volatile("" : "=r"(n) : "0"(n))
#define STEP(i) __asm__ volatile("addi %0,%0," #i : "=r"(depth) : "0"(depth))

void gsPushMatrix(void) {
    /* FAKE(asm): SDK stack depth and transfer registers */
    register int depth __asm__("$14") = gMatrixDepth;
    register int *entry __asm__("$15");
    register char *message __asm__("$4");
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");
    register int available __asm__("$1");

    GTE_OP("nop"); GTE_OP(".set noat");
    available = depth < 640; KEEP(available);
    if (!available) {
        GTE_OP(".set at");
        __asm__ volatile("sw $31,%0" : "=m"(gMatrixLink)); /* FAKE(asm): preserve caller link */
        message = gMatrixOverflow;
        __asm__ volatile("jal bootPrintf" : : "r"(message) : "memory"); /* FAKE(asm): stackless call */
        __asm__ volatile("lw $31,%0" : : "m"(gMatrixLink)); /* FAKE(asm): restore caller link */
        GTE_OP("nop");
        return;
    }
    /* FAKE(asm): add the byte depth before the low relocation */
    __asm__ volatile("lui %0,%%hi(gMatrixStack)" : "=r"(entry));
    entry = (int *)((char *)entry + depth); KEEP(entry);
    __asm__ volatile("addiu %0,%0,%%lo(gMatrixStack)" : "=r"(entry) : "0"(entry)); /* FAKE(asm): stack base */
    GTE_STATUS(0,x);
    GTE_STATUS(1,y);
    entry[0] = x;
    entry[1] = y;
    GTE_STATUS(2,x);
    GTE_STATUS(3,y);
    entry[2] = x;
    entry[3] = y;
    GTE_STATUS(4,x);
    GTE_OP("nop");
    entry[4] = x;
    GTE_STATUS(5,x);
    GTE_STATUS(6,y);
    GTE_STATUS(7,z);
    entry[5] = x;
    entry[6] = y;
    entry[7] = z;
    STEP(32); gMatrixDepth = depth;
}

void gsPopMatrix(void) {
    /* FAKE(asm): SDK stack depth and transfer registers */
    register int depth __asm__("$14") = gMatrixDepth;
    register int *entry __asm__("$15");
    register char *message __asm__("$4");
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");

    GTE_OP("nop");
    if (depth <= 0) {
        __asm__ volatile("sw $31,%0" : "=m"(gMatrixLink)); /* FAKE(asm): preserve caller link */
        message = gMatrixUnderflow;
        __asm__ volatile("jal bootPrintf" : : "r"(message) : "memory"); /* FAKE(asm): stackless call */
        __asm__ volatile("lw $31,%0" : : "m"(gMatrixLink)); /* FAKE(asm): restore caller link */
        GTE_OP("nop");
        return;
    }
    STEP(-32); gMatrixDepth = depth;
    /* FAKE(asm): add the byte depth before the low relocation */
    __asm__ volatile("lui %0,%%hi(gMatrixStack)" : "=r"(entry));
    entry = (int *)((char *)entry + depth); KEEP(entry);
    __asm__ volatile("addiu %0,%0,%%lo(gMatrixStack)" : "=r"(entry) : "0"(entry)); /* FAKE(asm): stack base */
    x = entry[0]; KEEP(x);
    y = entry[1]; KEEP(y);
    GTE_CONTROL(0,x);
    GTE_CONTROL(1,y);
    x = entry[2]; KEEP(x);
    y = entry[3]; KEEP(y);
    GTE_CONTROL(2,x);
    GTE_CONTROL(3,y);
    x = entry[4]; KEEP(x);
    GTE_OP("nop");
    GTE_CONTROL(4,x);
    GTE_OP("nop");
    x = entry[5]; KEEP(x);
    y = entry[6]; KEEP(y);
    z = entry[7]; KEEP(z);
    GTE_CONTROL(5,x);
    GTE_CONTROL(6,y);
    GTE_CONTROL(7,z);
}
