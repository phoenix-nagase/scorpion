extern int bootPrintf(const char *, ...);
extern char gSequenceFullMessage[];
extern unsigned gSequenceMask;
extern void initSequence(short, short, unsigned char *);

short openSequence(unsigned char *data, short bank) {
    short seq;
    int index;
    unsigned char found;
    if (gSequenceMask == -1) {
        bootPrintf(gSequenceFullMessage);
        return -1;
    }
    index = 0;
    found = 0;
    while (!found) {
        if (!(gSequenceMask & (1 << index))) {
            seq = index;
            found = 1;
        }
        ++index;
    }
    gSequenceMask |= 1 << seq;
    initSequence(seq, bank, data);
    return seq;
}
