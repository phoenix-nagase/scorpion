#include "launcher.h"

void resetScreen(void);
void setupInitial(void);
void setupTables(void);
void setupArtwork(void);

void initScreen(void) {
    resetScreen();
    setupInitial();
    setupTables();
    setupArtwork();
}
