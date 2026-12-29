typedef struct {
    unsigned int start;
    int size;
} SplitBlock;

extern SplitBlock *gSpuBlocks;
extern int gSpuBlockIndex;

#define FREE 0x80000000u
#define LAST 0x40000000u
#define ADDRESS 0x0FFFFFFFu

extern int gSpuAddressShift, gSpuBlockCapacity, gSpuReverbReserved;
extern unsigned int gSpuReverbAddress;
extern void coalesceSpuBlocks(void);

extern int splitSpuBlock(int, unsigned, int);

int allocateSpuAt(int addr, int size) {
    int mask = 1 << gSpuAddressShift;
    int reserved, temp, left;
    register int prefix __asm__("$5"); /* FAKE(asm): preserve SDK register allocation */
    register int i __asm__("$4"); /* FAKE(asm): preserve SDK register allocation */
    int address;
    register int slots __asm__("$2"); /* FAKE(asm): keep the store order through v0 */
    unsigned start;
    SplitBlock *p;
    if (!gSpuReverbReserved) reserved = 0;
    else reserved = (0x10000 - gSpuReverbAddress) << gSpuAddressShift;
    mask--;
    temp = size;
    if (size & ~mask) temp = size + mask;
    size = temp >> gSpuAddressShift;
    size <<= gSpuAddressShift;
    address = addr;
    __asm__("" : "=r"(address) : "0"(address)); /* FAKE(asm): preserve SDK register allocation */
    if (address & ~mask) addr = address + mask;
    address = addr >> gSpuAddressShift;
    address <<= gSpuAddressShift;
    if (address < 0x1010 || address + size > (0x10000 << gSpuAddressShift) - reserved) return -1;
    if (gSpuBlocks[0].start & LAST) {
        register int end __asm__("$2"); /* FAKE(asm): preserve SDK register allocation */
        prefix = address - 0x1010;
        __asm__("" : "=r"(prefix) : "0"(prefix)); /* FAKE(asm): preserve SDK register allocation */
        end = gSpuBlocks[0].size + 0x1010;
        __asm__("" : "=r"(end) : "0"(end)); /* FAKE(asm): preserve SDK register allocation */
        left = end - address - size;
        if (prefix > 0) {
            if (gSpuBlockIndex > gSpuBlockCapacity - 2) return -1;
            slots = FREE | 0x1010;
            __asm__("" : "=r"(slots) : "0"(slots)); /* FAKE(asm): keep the store order through v0 */
            gSpuBlocks[0].start = slots;
            slots = (address + size) | LAST;
            __asm__("" : "=r"(slots) : "0"(slots)); /* FAKE(asm): keep the store order through v0 */
            gSpuBlocks[2].start = slots;
            slots = 2;
            __asm__("" : "=r"(slots) : "0"(slots)); /* FAKE(asm): keep the store order through v0 */
            gSpuBlocks[0].size = prefix;
            gSpuBlocks[1].start = address;
            gSpuBlocks[1].size = size;
            gSpuBlocks[2].size = left;
        } else {
            if (gSpuBlockIndex > gSpuBlockCapacity - 1) return -1;
            slots = (address + size) | LAST;
            __asm__("" : "=r"(slots) : "0"(slots)); /* FAKE(asm): keep the store order through v0 */
            gSpuBlocks[1].start = slots;
            slots = 1;
            __asm__("" : "=r"(slots) : "0"(slots)); /* FAKE(asm): keep the store order through v0 */
            gSpuBlocks[0].start = address;
            gSpuBlocks[0].size = size;
            gSpuBlocks[1].size = left;
        }
        gSpuBlockIndex = slots;
        goto done; /* FAKE(goto): preserve the split, error and cleanup paths */
failed:
        return -1;
    } else {
        coalesceSpuBlocks();
        i = 0;
        {
            unsigned current, bits = ADDRESS;
            __asm__("" : "=r"(bits) : "0"(bits)); /* FAKE(asm): hold the loop mask across the exit */
            for (;; i++) {
                p = &gSpuBlocks[i];
                start = p->start;
                if ((int)start < 0) {
                    start &= bits;
                    if (address >= start) {
                        if (address < start + p->size || (gSpuBlocks[i + 1].start & LAST)) {
                            __asm__ volatile("# split" : "=r"(i) : "0"(i) : "memory"); /* FAKE(asm): reload the selected block after the range checks */
                            current = gSpuBlocks[i].start;
                            current &= bits;
                            left = gSpuBlocks[i].size - (address - current);
                            if (left >= size) {
                                start = address;
                                goto split;
                            }
                        }
                    } else {
                        left = p->size;
                        if (left >= size) goto split;
                    }
                } else if (start & LAST) break;
            }
            start &= bits;
            left = p->size - reserved;
            if (left < size) goto failed;
        }
split:
        address = splitSpuBlock(i, start, size);
    }
done:
    coalesceSpuBlocks();
    return address;
}
