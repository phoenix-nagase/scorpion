#include "scene.h"

extern void setMasterVolume(short, short);
extern void setSoundMix(unsigned char, unsigned char, unsigned char);
extern void setInputVolume(unsigned char, short, short);
extern void setLoaderSpuMode(int);
extern void func_80026780(void);

void setupSelectionScene(void) {
    unsigned int i;
    for (i = 0; i < 2; i++) {
        gSelectionTableA[i].tags = gSelectionTagsA[i];
        gSelectionTableB[i].tags = gSelectionTagsB[i];
        gSelectionSmallTable[i].tags = gSelectionSmallTags[i];
        gSelectionTableA[i].depth = 12;
        gSelectionTableB[i].depth = 12;
        gSelectionSmallTable[i].depth = 4;
    }
    setMasterVolume(127, 127);
    setSoundMix(0, 0, 1);
    setInputVolume(0, 127, 127);
    setLoaderSpuMode(0);
    setupSelectionLights();
    func_80026780();
}

void initSelection(void) {
    initSelectionDevices();
    initSelectionDisplay();
    setupSelectionScene();
}
