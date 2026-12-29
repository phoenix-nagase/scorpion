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

int splitSpuBlock(int i, unsigned addr, int size) {
    int length = size;
    unsigned address = addr;
    unsigned original = gSpuBlocks[i].start;
    int total = gSpuBlocks[i].size;
    int prefix = address - (original & ADDRESS);
    unsigned tailStart;
    int tailSize;
    unsigned middleStart;
    int middleSize;
    unsigned frontStart;
    int frontSize;
    int reserve, available;

    if (!gSpuReverbReserved) reserve = 0;
    else reserve = (0x10000 - gSpuReverbAddress) << gSpuAddressShift;
    if (original & LAST) available = total - prefix - reserve;
    else available = total - prefix;
    if (available < length) return -1;
    if (original & LAST) {
        if (prefix > 0) {
            if (gSpuBlockCapacity - 2 < gSpuBlockIndex) return -1;
            gSpuBlocks[gSpuBlockIndex].size = prefix;
            gSpuBlocks[gSpuBlockIndex].start = (gSpuBlocks[gSpuBlockIndex].start & ADDRESS) | FREE;
            ++gSpuBlockIndex;
            gSpuBlocks[gSpuBlockIndex].start = address;
            gSpuBlocks[gSpuBlockIndex].size = length;
        } else {
            if (gSpuBlockCapacity - 1 < gSpuBlockIndex) return -1;
            gSpuBlocks[gSpuBlockIndex].size = length;
            gSpuBlocks[gSpuBlockIndex].start &= ADDRESS;
        }
        ++gSpuBlockIndex;
        gSpuBlocks[gSpuBlockIndex].start = ((original & ADDRESS) + prefix + length) | LAST;
        gSpuBlocks[gSpuBlockIndex].size = total - prefix - length;
    } else if (prefix > 0) {
        if (available == length) { if (gSpuBlockCapacity - 2 < gSpuBlockIndex) return -1; }
        else if (gSpuBlockCapacity - 1 < gSpuBlockIndex) return -1;
        gSpuBlocks[i].size = prefix;
        tailStart = gSpuBlocks[gSpuBlockIndex].start;
        tailSize = gSpuBlocks[gSpuBlockIndex].size;
        gSpuBlocks[gSpuBlockIndex].start = address;
        gSpuBlocks[gSpuBlockIndex].size = length;
        gSpuBlocks[gSpuBlockIndex + 1].start = tailStart;
        gSpuBlocks[gSpuBlockIndex + 1].size = tailSize;
        ++gSpuBlockIndex;
        if (available >= length) {
            middleStart = gSpuBlocks[gSpuBlockIndex].start;
            middleSize = gSpuBlocks[gSpuBlockIndex].size;
            gSpuBlocks[gSpuBlockIndex].start = ((original & ADDRESS) + prefix + length) | FREE;
            gSpuBlocks[gSpuBlockIndex].size = available - length;
            gSpuBlocks[gSpuBlockIndex + 1].start = middleStart;
            gSpuBlocks[gSpuBlockIndex + 1].size = middleSize;
            ++gSpuBlockIndex;
        }
    } else {
        if (length < available && gSpuBlockCapacity - 1 < gSpuBlockIndex) return -1;
        gSpuBlocks[i].size = length;
        gSpuBlocks[i].start &= ADDRESS;
        if (length < available) {
            frontStart = gSpuBlocks[gSpuBlockIndex].start;
            frontSize = gSpuBlocks[gSpuBlockIndex].size;
            gSpuBlocks[gSpuBlockIndex].start = ((original & ADDRESS) + length) | FREE;
            gSpuBlocks[gSpuBlockIndex].size = available - length;
            gSpuBlocks[gSpuBlockIndex + 1].start = frontStart;
            gSpuBlocks[gSpuBlockIndex + 1].size = frontSize;
            ++gSpuBlockIndex;
        }
    }
    coalesceSpuBlocks();
    return address;
}
