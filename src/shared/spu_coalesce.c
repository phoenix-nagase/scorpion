typedef struct {
    unsigned int start, size;
} SoundBlock;

extern SoundBlock *gSpuBlocks;
extern int gSpuBlockIndex;

#define FREE 0x80000000u
#define LAST 0x40000000u
#define EMPTY 0x2FFFFFFFu
#define ADDRESS 0x0FFFFFFFu

void coalesceSpuBlocks(void) {
    int i, j;
    unsigned int start, size;
    for (i = 0; i <= gSpuBlockIndex; ) {
        if (gSpuBlocks[i].start & FREE) {
            j = i + 1;
            while (1) {
                if (gSpuBlocks[j].start == EMPTY) j++;
                else break;
            }
            if ((gSpuBlocks[j].start & FREE) &&
                (gSpuBlocks[j].start & ADDRESS) == (gSpuBlocks[i].start & ADDRESS) + gSpuBlocks[i].size) {
                gSpuBlocks[j].start = EMPTY;
                gSpuBlocks[i].size += gSpuBlocks[j].size;
                continue;
            }
        }
        i++;
    }
    for (i = 0; i <= gSpuBlockIndex; i++) {
        if (!gSpuBlocks[i].size) gSpuBlocks[i].start = EMPTY;
    }
    for (i = 0; i <= gSpuBlockIndex; i++) {
        if (gSpuBlocks[i].start & LAST) break;
        for (j = i + 1; j <= gSpuBlockIndex; j++) {
            if (gSpuBlocks[j].start & LAST) break;
            if ((gSpuBlocks[j].start & ADDRESS) < (gSpuBlocks[i].start & ADDRESS)) {
                start = gSpuBlocks[i].start;
                size = gSpuBlocks[i].size;
                gSpuBlocks[i].start = gSpuBlocks[j].start;
                gSpuBlocks[i].size = gSpuBlocks[j].size;
                gSpuBlocks[j].start = start;
                gSpuBlocks[j].size = size;
            }
        }
    }
    for (i = 0; i <= gSpuBlockIndex; i++) {
        if (gSpuBlocks[i].start & LAST) break;
        if (gSpuBlocks[i].start == EMPTY) {
            gSpuBlocks[i].start = gSpuBlocks[gSpuBlockIndex].start;
            gSpuBlocks[i].size = gSpuBlocks[gSpuBlockIndex].size;
            gSpuBlockIndex = i;
            break;
        }
    }
    for (i = gSpuBlockIndex - 1; i >= 0; i--) {
        if (!(gSpuBlocks[i].start & FREE)) break;
        gSpuBlocks[i].start = (gSpuBlocks[i].start & ADDRESS) | LAST;
        gSpuBlocks[i].size += gSpuBlocks[gSpuBlockIndex].size;
        gSpuBlockIndex = i;
    }
}
