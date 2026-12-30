#include "types.h"

extern u32 *gCounterIrq;
extern u32 gCounterBits[];

int disableCounterIrq(unsigned id) {
    register unsigned offset __asm__("$4") = (id & 0xffff) * 4; /* FAKE(asm): retain offset in a0 */
    register u32 *port __asm__("$5"); /* FAKE(asm): separate port and mask addresses */
    register u32 base __asm__("$2"); /* FAKE(asm): keep mask lookup in v0 */
    register u32 enabled __asm__("$3"); /* FAKE(asm): preserve previous interrupt mask */
    /* FAKE(asm): interleave high and low relocations as in the SDK */
    __asm__ volatile("lui %0, %%hi(gCounterIrq)\n\tlui %1, %%hi(gCounterBits)\n\tlw %0, %%lo(gCounterIrq)(%0)"
                     : "=r"(port), "=r"(base), "=r"(offset) : "2"(offset) : "memory");
    base += offset;
    /* FAKE(asm): apply the low relocation after indexing */
    __asm__ volatile("lw %0, %%lo(gCounterBits)(%0)" : "=r"(base) : "0"(base) : "memory");
    enabled = port[1];
    base = ~base;
    base &= enabled;
    port[1] = base;
    __asm__(""); /* FAKE(asm): retain store before return */
    return 1;
}
