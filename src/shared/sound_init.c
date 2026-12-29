extern void initSoundRegisters(int hot);

void initGameSoundRegisters(void) {
    initSoundRegisters(0);
}

void restartGameSoundRegisters(void) {
    initSoundRegisters(1);
}
