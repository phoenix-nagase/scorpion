#include "launcher.h"
extern int gPhase;
int drawDelay(void);
int setupBuffers(void);
int fadeScreen(void);
int holdScreen(int);

void updateScreen(void) {
    switch (gPhase) {
    case 0: gPhase += drawDelay(); break;
    case 1: gPhase += setupBuffers(); break;
    case 2: gPhase += fadeScreen(); break;
    case 3: gPhase += holdScreen(1); break;
    case 4: gFinished = 1; break;
    }
}
