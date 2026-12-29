#include "selection_transform.h"

extern void destroyMenuGroup(SelectionTask *);
int gScoreRunDelay;
extern short registerMenuCallback(void (*)());
short gFileBackdropId, gFileSpriteId;

void scaleDemoBackdrop(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    g->scale.x = 8192;
    g->scale.y = 8192;
    if (gScoreRunDelay == 1 || gScoreRunDelay == 2) destroyMenuGroup(task);
}

void moveDemoSprite(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    task->visible = 0;
    switch (task->flags) {
    case 0:
        g->velocity.x = 3;
        g->velocity.y = 2;
        task->flags++;
        break;
    case 1:
        if (g->position.x * 2 < -320 || g->position.x * 2 > 320) g->velocity.x = -g->velocity.x;
        if (g->position.y * 2 < -320 || g->position.y * 2 > 320) g->velocity.y = -g->velocity.y;
        break;
    }
    if (gScoreRunDelay == 1 || gScoreRunDelay == 2) destroyMenuGroup(task);
}

void registerDemoSprites(void) {
    gFileBackdropId = registerMenuCallback(scaleDemoBackdrop);
    gFileSpriteId = registerMenuCallback(moveDemoSprite);
}

extern u8 *gFileScratch, *gFileImageA, *gFileImageB, *gFileCursor;
extern u8 gFileSpriteBody[], gFileSpritePart[], gFileBackdropBody[], gFileBackdropParts[];
extern int DrawSync(int), VSync(int);
extern u8 *unpackSelection(u8 *, u8 *);
extern void uploadSelectionTextures(u8 **, unsigned short);
extern SelectionTask *createMenuSpriteGroup(short, void *, unsigned, void *);

void initFileSprites(void) {
    u8 *images[2];
    DrawSync(0);
    VSync(0);
    gFileCursor = gFileScratch;
    images[0] = gFileCursor;
    gFileCursor = unpackSelection(gFileImageA, gFileCursor);
    images[1] = gFileCursor;
    gFileCursor = unpackSelection(gFileImageB, gFileCursor);
    uploadSelectionTextures(images, 2);
    DrawSync(0);
    gScoreRunDelay = 0;
    createMenuSpriteGroup(gFileSpriteId, gFileSpriteBody, 1, gFileSpritePart);
    createMenuSpriteGroup(gFileBackdropId, gFileBackdropBody, 2, gFileBackdropParts);
}

int gFileStep, gFileDelay, gFileResult;
extern int gFileWriteMode;
extern int updateScoreFile(int);
extern void setLoaderSpuMode(int);

int runSelectionFiles(void) {
    if (gFileResult) {
        int result = gFileResult;
        if (!gFileDelay) gFileDelay = 2;
        if (--gFileDelay) return 0;
        gFileResult = 0;
        gFileDelay = 0;
        return result;
    }
    switch (gFileStep) {
    case 0:
        gFileStep++;
        initFileSprites();
        setLoaderSpuMode(1);
        break;
    case 1:
        gFileStep += updateScoreFile(gFileWriteMode);
        break;
    case 2:
        gFileStep = 0;
        gFileResult = 1;
        setLoaderSpuMode(0);
        break;
    }
    return 0;
}
