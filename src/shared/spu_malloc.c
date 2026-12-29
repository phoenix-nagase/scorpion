typedef struct {
    unsigned int start, size;
} SoundBlock;

extern SoundBlock *gSpuBlocks;
extern int gSpuBlockIndex;

#define FREE 0x80000000u
#define LAST 0x40000000u
#define ADDRESS 0x0FFFFFFFu

extern int gSpuAddressShift, gSpuBlockCapacity, gSpuReverbReserved;
extern unsigned int gSpuReverbAddress;
extern void coalesceSpuBlocks(void);

int SpuMalloc(int size) {
    int i = 0, index = -1;
    int alignment = 1 << gSpuAddressShift;
    int reserved, temp;
    SoundBlock *blocks;
    if (!gSpuReverbReserved) reserved = 0;
    else reserved = (0x10000 - gSpuReverbAddress) << gSpuAddressShift;
    alignment--;
    temp = size;
    if (size & ~alignment) temp = size + alignment;
    size = temp >> gSpuAddressShift;
    size <<= gSpuAddressShift;
    if (gSpuBlocks[0].start & LAST) index = 0;
    else {
        coalesceSpuBlocks();
        for (; i < gSpuBlockCapacity; i++) {
            if ((gSpuBlocks[i].start & LAST) ||
                ((gSpuBlocks[i].start & FREE) && gSpuBlocks[i].size >= size)) {
                index = i;
                break;
            }
        }
    }
    if (index == -1) return -1;
    blocks = gSpuBlocks;
    if (blocks[index].start & LAST) {
        int next;
        unsigned mask;
        if (index >= gSpuBlockCapacity) return -1;
        if (blocks[index].size - reserved < size) return -1;
        mask = ADDRESS;
        next = index + 1;
        /* FAKE(asm): reload the split block after choosing the next slot. */
        __asm__("" : "=r"(next) : "0"(next), "r"(mask) : "memory");
        blocks[next].start = ((blocks[index].start & mask) + size) | LAST;
        blocks[next].size = blocks[index].size - size;
        gSpuBlockIndex = next;
        blocks[index].size = size;
        blocks[index].start &= ADDRESS;
        coalesceSpuBlocks();
        return gSpuBlocks[index].start;
    } else {
        unsigned len = blocks[index].size;
        if (len > size && gSpuBlockIndex < gSpuBlockCapacity) {
            unsigned tail = size + blocks[index].start;
            int slot = gSpuBlockIndex;
            SoundBlock *end = gSpuBlocks + slot;
            unsigned int start = end->start;
            unsigned int old = end->size;
            end->start = tail | FREE;
            end->size = len - size;
            gSpuBlockIndex = slot + 1;
            end[1].start = start;
            end[1].size = old;
        }
        gSpuBlocks[index].size = size;
        gSpuBlocks[index].start &= ADDRESS;
        coalesceSpuBlocks();
        return gSpuBlocks[index].start;
    }
}
