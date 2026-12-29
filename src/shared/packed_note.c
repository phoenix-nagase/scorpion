extern void startStereoNote(short, short, unsigned short, short, unsigned short, unsigned short);

void playPackedCue(int program, unsigned note, unsigned short left, unsigned short right) {
    startStereoNote(program >> 8, program & 255, note >> 8, note & 255, left, right);
}
