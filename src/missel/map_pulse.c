#include "selection_transform.h"
#include "../tittle/title_sprite.h"

int gMapPhase;
extern int gSelectionFrames;
extern void destroyMenuGroup(SelectionTask *);

typedef struct { int fields[5]; TitleSprite *sprite; } MapSprite;
#define COLOR(value) node->sprite->r = value; node->sprite->g = value; node->sprite->b = value

void updateMapPulse(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    MapSprite *node = (MapSprite *)g->base.nodes;
    unsigned phase;
    register u8 color __asm__("$5"); /* FAKE(asm): preserve the color register */
    switch (task->flags) {
    case 0:
        task->flags++;
        g->position.x = 150;
        g->position.y = 160;
        color = 70; COLOR(color);
        break;
    case 1:
        color = 70;
        if (gMapPhase == 5) {
            phase = gSelectionFrames * 6;
            __asm__("" : "=r"(phase) : "0"(phase)); /* FAKE(asm): retain full phase before masking */
            color = phase & 126;
            if ((phase & 255) >= 128) {
                register int peak __asm__("$2") = 128; /* FAKE(asm): hold the peak in v0 */
                phase &= 127;
                color = peak - phase;
            }
        }
        COLOR(color);
        break;
    }
    if (gMapPhase == 1 || gMapPhase == 2) destroyMenuGroup(task);
}
