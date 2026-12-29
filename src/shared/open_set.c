extern int bootPrintf(const char *, ...);
extern char gSequenceFullMessage[];
extern unsigned gSequenceMask;
extern int initSequenceTrack(short, short, short, unsigned char *);

short openSequenceSet(unsigned char *data, short bank, short tracks) {
    short i;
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
    for (i = 0; i < tracks; ++i) {
        data += initSequenceTrack(seq, i, bank, data);
    }
    return seq;
}
