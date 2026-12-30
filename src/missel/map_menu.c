#include "selection_task.h"
#include "../tittle/title_sprite.h"

extern volatile u8 gScorePadType[];
extern volatile u16 gScorePortPressed[];
extern unsigned gSelectionFrames;
int gMapPhase, gMapAction, gMapMenuLock;
extern void playSelectionSound(int, int), destroyMenuGroup(SelectionTask *);
typedef struct { int fields[5]; TitleSprite *sprite; int tail[2]; } MapChoice;
#define PRESS_OK() if (gScorePortPressed[0] & 0x820) { playSelectionSound(1, 0); gMapPhase = 1; }
#define OPEN_MENU() { playSelectionSound(4, 0); gMapPhase = 3; gMapAction = 3; goto opened; } /* FAKE(goto): skip cancel on open */

void func_8002E4CC(SelectionTask *task) {
    MapChoice *nodes, *current;
    TitleSprite *sprite;
    unsigned i, phase;
    u8 color;
    if (gMapPhase == 4 && !gMapAction) gMapPhase = 0;
    switch (gScorePadType[0]) {
    case 0x41:
        if ((gScorePortPressed[0] & 0x100) && !gMapPhase && !gMapMenuLock) goto open; /* FAKE(goto): share controller handler */
        break;
    case 0x23:
        if ((gScorePortPressed[0] & 8) && !gMapPhase && !gMapMenuLock) {
        open:
            OPEN_MENU();
        }
        break;
    default: goto opened; /* FAKE(goto): unknown controller */
    }
    if ((gScorePortPressed[0] & 0x150) && gMapPhase == 3) {
        playSelectionSound(4, 0);
        gMapPhase = 0;
        gMapAction = 0;
    }
opened:
    nodes = (MapChoice *)task->groups->nodes;
    if (gMapPhase == 3) {
        task->visible = 1;
        if (gScorePortPressed[0] & 0x1000) {
            playSelectionSound(0, 0);
            gMapAction--;
        }
        if (gScorePortPressed[0] & 0x4000) {
            playSelectionSound(0, 0);
            gMapAction++;
        }
        if (gMapAction >= 6) gMapAction = 3;
        if (gMapAction < 3) gMapAction = 5;
        for (i = 0; i < 3; ++i) {
            current = nodes + i;
            sprite = current->sprite;
            sprite->r = 78;
            sprite->g = 78;
            sprite->b = 78;
        }
        switch (gMapAction) {
        case 3: current = nodes; PRESS_OK(); break;
        case 4: current = nodes + 1; PRESS_OK(); break;
        case 5: PRESS_OK(); break;
        }
        phase = gSelectionFrames * 6;
        __asm__("" : "=r"(phase) : "0"(phase)); /* FAKE(asm): hold pulse phase */
        if ((phase & 255) < 128) color = phase & 126;
        else color = 128 - (phase & 127);
        sprite = current->sprite;
        sprite->r = color;
        sprite->g = color;
        sprite->b = color;
    } else task->visible = 0;
    if (gMapPhase == 1 || gMapPhase == 2) destroyMenuGroup(task);
}
