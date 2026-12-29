#include "selection_task.h"

extern SelectionTask *gSelectionTaskList[];
extern volatile int gSelectionTaskCount;
extern void (*gSelectionCallbacks[])(SelectionTask *, int);
extern void sortMenuWords(SelectionTask **, int, int, int (*)(SelectionTask *, SelectionTask *));

int compareSelectionTasks(SelectionTask *a, SelectionTask *b) {
    return a->priority - b->priority;
}

void sortSelectionTasks(void) {
    unsigned i;
    for (i = 0; i < 127; i++) {
        SelectionTask *task = gMenuContainerUsed[i];
        if (task) {
            gSelectionTaskList[gSelectionTaskCount++] = task;
            gMenuContainerFlags[i] = 1;
        }
    }
    if (gSelectionTaskCount >= 2) sortMenuWords(gSelectionTaskList, 0, gSelectionTaskCount - 1, compareSelectionTasks);
}

void runSelectionTasks(int phase) {
    unsigned i;
    for (i = 0; i < gSelectionTaskCount; i++) {
        SelectionTask *task = gSelectionTaskList[i];
        gSelectionCallbacks[task->callback](task, phase);
    }
}
