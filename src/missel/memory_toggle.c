#include "types.h"

extern volatile u16 gScorePortPressed[];
extern void updateMemoryPanel(void);
u16 gSelectionMemoryActive;

void toggleMemoryView(void) {
    if (gScorePortPressed[1] & 0x800) gSelectionMemoryActive = !gSelectionMemoryActive;
    if (gSelectionMemoryActive) updateMemoryPanel();
}
