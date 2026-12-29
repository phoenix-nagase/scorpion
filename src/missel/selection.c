typedef struct {
    unsigned int unknown[84];
    int count;
    int index;
    unsigned char ids[16];
    int otherCount;
    int otherIndex;
    unsigned char otherIds[16];
    int secondaryCount;
    unsigned char secondaryIds[32];
} SelectionState;

extern volatile SelectionState *gSelectionState;

int appendSelection(unsigned char id) {
    gSelectionState->ids[gSelectionState->count++] = id;
    return gSelectionState->count - 1;
}

int appendSecondarySelection(unsigned char id) {
    gSelectionState->secondaryIds[gSelectionState->secondaryCount++] = id;
    return gSelectionState->secondaryCount - 1;
}

void removeSelection(int index) {
    for (; index < gSelectionState->count - 1; index++) {
        gSelectionState->ids[index] = gSelectionState->ids[index + 1];
    }
    gSelectionState->count--;
    gSelectionState->index = 0;
}

void removeSecondarySelection(int index) {
    for (; index < gSelectionState->secondaryCount - 1; index++) {
        gSelectionState->secondaryIds[index] = gSelectionState->secondaryIds[index + 1];
    }
    gSelectionState->secondaryCount--;
}
