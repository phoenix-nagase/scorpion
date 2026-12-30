#ifndef GTE_IO_H
#define GTE_IO_H

__asm__(".include \"gte_macros.inc\""); /* FAKE(asm): use the same GTE instruction macros in C and generated assembly */

/* PSX geometry coprocessor transfers. The register number must be a literal.
 * Callers supply the delay before consuming a result or starting a command. */
#define GTE_LOAD(reg, ptr, offset) \
    __asm__ volatile("lwc2 $" #reg ", " #offset "(%0)" : : "r"(ptr) : "memory")
#define GTE_STORE(reg, ptr, offset) \
    __asm__ volatile("swc2 $" #reg ", " #offset "(%0)" : : "r"(ptr) : "memory")
#define GTE_LOAD_WORD(reg, word) __asm__ volatile("lwc2 $" #reg ", %0" : : "m"(word))
#define GTE_WRITE(reg, x) __asm__ volatile("mtc2 %0, $" #reg : : "r"(x))
#define GTE_CONTROL(reg, x) __asm__ volatile("ctc2 %0, $" #reg : : "r"(x))
#define GTE_READ(reg, x) __asm__ volatile("mfc2 %0, $" #reg : "=r"(x))
#define GTE_STATUS(reg, x) __asm__ volatile("cfc2 %0, $" #reg : "=r"(x))

#define GTE_OP(op) __asm__ volatile(op)
#define GTE_RUN(op) __asm__ volatile("nop\n\t" op)
#define GTE_VERTEX(v) GTE_LOAD(0, v, 0); GTE_LOAD(1, v, 4)
#define GTE_VERTICES(a, b, c) GTE_VERTEX(a); \
    GTE_LOAD(2, b, 0); GTE_LOAD(3, b, 4); GTE_LOAD(4, c, 0); GTE_LOAD(5, c, 4)
#define GTE_VECTOR(v) GTE_LOAD(9, v, 0); GTE_LOAD(10, v, 4); GTE_LOAD(11, v, 8)
#define GTE_RESULT(v) GTE_STORE(9, v, 0); GTE_STORE(10, v, 4); GTE_STORE(11, v, 8)
#define GTE_MAC(v) GTE_STORE(25, v, 0); GTE_STORE(26, v, 4); GTE_STORE(27, v, 8)
#endif
