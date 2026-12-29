extern unsigned char gPadBuffers[2][16];
extern int InitPAD(unsigned char *, int, unsigned char *, int);
extern int StartPAD(void);
extern void ChangeClearPAD(int);

void initPadBuffers(void) {
    InitPAD(gPadBuffers[0], 16, gPadBuffers[1], 16);
    StartPAD();
    ChangeClearPAD(0);
}
