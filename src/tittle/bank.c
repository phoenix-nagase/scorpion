extern unsigned char *gTitleBank[], gTitleBankBodyData[], gTitleBankHeadData[];

void initTitleBank(void) {
    gTitleBank[0] = gTitleBankBodyData;
    gTitleBank[1] = gTitleBankHeadData;
}
