extern int gSelectionTaskCount, gSelectionObjectCount;
extern unsigned int gMenuContainerUsed[], gSelectionCallbacks[];
extern volatile unsigned char gMenuContainerFlags[], gMenuSpriteUsed[], gMenuLineUsed[], gMenuBoxUsed[];
extern volatile unsigned char gMenuLineNodeUsed[], gMenuBoxNodeUsed[], gMenuSpriteNodeUsed[];
extern volatile unsigned char gMenuViewNodeUsed[], gMenuShapeUsed[], gMenuBody2DUsed[], gMenuBody3DUsed[];

void resetSelectionObjects(void) {
    int i;
    gSelectionTaskCount = 0;
    gSelectionObjectCount = 0;
    for (i = 0; i < 127; i++) {
        gMenuContainerUsed[i] = 0;
        gMenuContainerFlags[i] = 0;
    }
    for (i = 71; i >= 0; i--) gSelectionCallbacks[i] = 0;
    for (i = 0; i < 127; i++) gMenuSpriteUsed[i] = 0;
    for (i = 0; i < 15; i++) gMenuLineUsed[i] = 0;
    for (i = 0; i < 7; i++) gMenuBoxUsed[i] = 0;
    for (i = 0; i < 15; i++) gMenuLineNodeUsed[i] = 0;
    for (i = 0; i < 7; i++) gMenuBoxNodeUsed[i] = 0;
    for (i = 0; i < 127; i++) gMenuSpriteNodeUsed[i] = 0;
    for (i = 0; i < 15; i++) gMenuViewNodeUsed[i] = 0;
    for (i = 0; i < 63; i++) gMenuShapeUsed[i] = 0;
    for (i = 0; i < 127; i++) gMenuBody2DUsed[i] = 0;
    for (i = 0; i < 63; i++) gMenuBody3DUsed[i] = 0;
}
