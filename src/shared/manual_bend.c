extern int bendSequenceNote(int, int, int, int);

int bendManualNote(int voice, short bank, short program, int note, unsigned short bend) {
    return (short)bendSequenceNote(32, bank, program, bend) ? 0 : -1;
}
