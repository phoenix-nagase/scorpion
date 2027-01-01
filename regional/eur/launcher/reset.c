#include "launcher.h"

void ResetCallback(void);
void SetVideoMode(int);
void SetGraphDebug(int);
void InitGeom(void);

void resetScreen(void) {
    ResetCallback();
    SetVideoMode(1);
    ResetGraph(0);
    SetGraphDebug(0);
    InitGeom();
}
