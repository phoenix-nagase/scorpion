extern unsigned char gBankStatus[];
extern unsigned int gBankAddresses[], gBankSizes[];
extern unsigned int SpuSetTransferStartAddr(unsigned int);
extern unsigned int SpuWrite(void *, unsigned int);
extern void setSpuTransferMode(int);

short transferSoundBank(void *data, short bank) {
    unsigned int address;
    if ((unsigned short)bank < 17) {
        if (gBankStatus[bank] != 2) return -1;
        address = gBankAddresses[bank];
        setSpuTransferMode(0);
        SpuSetTransferStartAddr(address);
        if (SpuWrite(data, gBankSizes[bank]) == gBankSizes[bank]) {
            gBankStatus[bank] = 1;
            return bank;
        }
    }
    return -1;
}
