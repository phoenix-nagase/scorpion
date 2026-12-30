extern char gStopPadBuffer[];
extern void biosInitStopPad(char *, int, char *, int);
extern void biosStartStopPad(void), ChangeClearPAD(int);

void initStopPad(void) {
    biosInitStopPad(gStopPadBuffer, 16, gStopPadBuffer + 16, 16);
    biosStartStopPad();
    ChangeClearPAD(0);
}
