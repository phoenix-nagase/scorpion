#include "types.h"

extern volatile u16 gScorePortPressed[];
extern void func_8002D6FC(void);
u16 gSelectionMemoryActive;

void toggleMemoryView(void) {
    if (gScorePortPressed[1] & 0x800) gSelectionMemoryActive = !gSelectionMemoryActive;
    if (gSelectionMemoryActive) func_8002D6FC();
}
