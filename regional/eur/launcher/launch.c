#include "launcher.h"

extern char gDispatcher[];
void CdRemove(void);
void CdInit(void);
void LoadExec(char *, u32, int);

void launch(void) {
    CdRemove();
    CdInit();
    LoadExec(gDispatcher, 0x801FFFF0, 0);
}
