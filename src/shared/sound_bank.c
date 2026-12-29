extern unsigned char gBankStatus[];
extern unsigned int gBankAddresses[];
extern short gOpenBankCount;
extern void *gBankBodies[];
extern void SpuFree(unsigned int);
extern short SsVabOpenHead(void *, short);
extern short transferSoundBank(void *, short);

void SsVabClose(short bank) {
    if (bank >= 0 && bank < 16 && gBankStatus[bank] == 1) {
        SpuFree(gBankAddresses[bank]);
        gBankStatus[bank] = 0;
        gOpenBankCount--;
    }
}

short loadSoundBank(void *head) {
    short bank = SsVabOpenHead(head, -1);
    if (bank != -1) bank = transferSoundBank(gBankBodies[bank], bank);
    return bank;
}
