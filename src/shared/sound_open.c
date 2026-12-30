extern short openSoundBank(void *, short, short, unsigned int);

short SsVabOpenHead(void *head, short bank) {
    return openSoundBank(head, bank, 0, 0);
}

short openSoundBankAt(void *head, short bank, unsigned int address) {
    return openSoundBank(head, bank, 1, address);
}

short openSoundBankAtAlt(void *head, short bank, unsigned int address) {
    return openSoundBank(head, bank, 1, address);
}
