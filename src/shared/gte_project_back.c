#include "gte_io.h"

#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define WRITTEN() __asm__ volatile("" ::: "memory")
#define DELAY() GTE_OP("nop")
#define STEP(n) __asm__ volatile("addi %0, %0, -1" : "=r"(n) : "0"(n))

int gsProjectBack(void *a, void *b, void *c,
             int *xy0, int *volatile xy1, int *volatile xy2,
             int *volatile fog, int *volatile area, int *volatile depth, int *volatile flags) {
    /* FAKE(asm): keep the stack argument and GTE result registers */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int sign __asm__("$9");
    register int result __asm__("$2");
    register int z __asm__("$8");
    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = flags; HOLD(p);
    GTE_STATUS(31,result); DELAY();
    *p = result; WRITTEN();
    GTE_OP("nclip");
    GTE_READ(24,sign);
    p = area; HOLD(p);
    *p = sign; WRITTEN();
    if (sign >= 0) {
        __asm__ volatile("addiu %0,$0,-1" : "=r"(result)); /* FAKE(asm): explicit reject immediate */
        GTE_STORE(12,xy0,0);
        goto done; /* FAKE(goto): shared return after first coordinate */
    }
    GTE_STORE(12,xy0,0);
    p = xy1; HOLD(p); DELAY(); GTE_STORE(13,p,0);
    p = xy2; HOLD(p); DELAY(); GTE_STORE(14,p,0);
    p = fog; HOLD(p); DELAY(); GTE_STORE(8,p,0);
    GTE_RUN("avsz3");
    GTE_READ(7,z);
    q = depth; HOLD(q);
    *q = z; WRITTEN();
    __asm__ volatile("addiu %0,$0,0" : "=r"(result)); /* FAKE(asm): explicit success immediate */
done:
    return result;
}
