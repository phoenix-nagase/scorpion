#include "gte_io.h"

#define SET_CONTROL(reg, value) \
    GTE_OP("nop"); \
    __asm__ volatile("addiu %0, $0, " #value : "=r"(temp)); \
    GTE_CONTROL(reg, temp)

void InitGeom(void) {
    /* FAKE(asm): pin the status word and the SDK control register scratch */
    register unsigned status __asm__("$2");
    register int temp __asm__("$8");

    __asm__ volatile("nop\n\tmfc0 %0, $12" : "=r"(status)); /* FAKE(asm): read CP0 status */
    status |= 0x40000000;
    __asm__ volatile("mtc0 %0, $12" : : "r"(status)); /* FAKE(asm): enable COP2 */
    SET_CONTROL(29, 0x155);
    SET_CONTROL(30, 0x100);
    SET_CONTROL(26, 1000);
    SET_CONTROL(27, -4194);
    GTE_OP("nop");
    temp = 0x1400000;
    GTE_CONTROL(28, temp);
    GTE_OP("nop");
    GTE_OP("ctc2 $0, $24");
    GTE_OP("ctc2 $0, $25");
    GTE_OP("nop");
}
