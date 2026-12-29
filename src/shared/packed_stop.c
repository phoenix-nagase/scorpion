/* PROTO: this wrapper also passes the low byte of the note. */
extern void stopManualNote(short, short, unsigned short, short);

void stopPackedCue(int program, unsigned note) {
    stopManualNote(program >> 8, program & 255, note >> 8, note & 255);
}
