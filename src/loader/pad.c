#include "types.h"

extern u8 gLoaderPadBuffer[][16];

void InitPAD(u8 *, int, u8 *, int);
void StartPAD(void);
void ChangeClearPAD(int);

void initLoaderPad(void) {
    InitPAD(gLoaderPadBuffer[0], 16, gLoaderPadBuffer[1], 16);
    StartPAD();
    ChangeClearPAD(0);
}
