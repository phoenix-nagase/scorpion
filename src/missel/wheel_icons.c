#include "selection_task.h"

typedef struct { short xy[8][2]; } WheelCoords;
extern WheelCoords gSelectionWheelBase, gSelectionWheelPositions, gSelectionWheelIcons;
extern short gSelectionWheelId, gSelectionWheelIconId;
extern void *gSelectionWheelSprites[];
extern u8 gSelectionWheelBody[], gSelectionWheelMarker[], gSelectionWheelIconBody[];
extern SelectionTask *createMenuSpriteGroup(short, void *, unsigned, void *);

#define ADD_ICON(size) \
    task = createMenuSpriteGroup(gSelectionWheelIconId, gSelectionWheelIconBody, 1, gSelectionWheelSprites[icon]); \
    task->priority = 30; \
    task->state[0] = pos.xy[index][0]; \
    task->state[1] = pos.xy[index][1]; \
    task->state[3] = value; \
    task->state[4] = (size)

void createWheelIcon(int value, int icon, int index) {
    WheelCoords base = gSelectionWheelBase;
    WheelCoords unused = gSelectionWheelPositions; /* FAKE(pad): retail copies a second set of wheel coordinates */
    WheelCoords pos = gSelectionWheelIcons;
    SelectionTask *task;
    task = createMenuSpriteGroup(gSelectionWheelId, gSelectionWheelBody, 1, gSelectionWheelMarker);
    task->priority = 30;
    task->state[0] = base.xy[index][0];
    task->state[1] = base.xy[index][1];
    task->state[2] = index * 45 * 4096;
    task->state[3] = value;
    task->state[4] = 0;
    if (index & 1) {
        ADD_ICON(64);
    } else {
        ADD_ICON(32);
    }
}
