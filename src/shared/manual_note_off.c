extern void stopSequenceNote(short, short, int, int);

void stopManualNote(short bank, short program, unsigned short note) {
    stopSequenceNote(32, bank, program, note);
}
