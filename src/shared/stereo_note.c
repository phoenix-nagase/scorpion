extern void startSequenceNote(short, short, short, unsigned short, unsigned short, unsigned short);

void startStereoNote(short bank, short program, unsigned short note, short fine,
                      unsigned short left, unsigned short right) {
    unsigned short volume, pan;
    if (left == right) {
        pan = 64;
        volume = left;
    } else if (left > right) {
        pan = (right << 6) / left;
        volume = left;
    } else {
        pan = 127 - (left << 6) / right;
        volume = right;
    }
    startSequenceNote(32, bank, program, note, volume, pan);
}
