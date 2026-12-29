extern char gStopPadBuffer[];
extern void func_80027338(char *, int, char *, int);
extern void func_800274B8(void), ChangeClearPAD(int);

void initStopPad(void) {
    func_80027338(gStopPadBuffer, 16, gStopPadBuffer + 16, 16);
    func_800274B8();
    ChangeClearPAD(0);
}
