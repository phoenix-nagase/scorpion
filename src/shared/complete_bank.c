extern unsigned char gBankStatus[];

int finalizeSoundBank(short bank) {
    if ((unsigned short)bank <= 16 && gBankStatus[bank] == 2) {
        gBankStatus[bank] = 1;
        return bank;
    }
    return -1;
}
