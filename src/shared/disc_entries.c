#include "boot.h"

typedef struct {
    int id, parent, sector;
    char name[32];
} DiscDirectory;

typedef struct { u8 bytes[4]; } DiscWord;
extern DiscDirectory gDiscDirectories[];
extern int gCdDebug;
extern int gCachedDirectory;
extern u8 gDirectoryBuffer[];
int readDiscSectors(int, int, void *);
void copyDiscBytes(void *, const void *, int);
extern DiscFile gDirectoryFiles[];
extern char gDirectoryReadError[], gDirectoryHeader[], gDirectoryFormat[], gDirectoryTotal[];
typedef struct { short dots; char end; } ParentName;
extern short gDirectoryDot;
extern ParentName gDirectoryParent;

int readDiscDirectory(int dir) {
    int i, sector;
    u8 *p;

    if (dir == gCachedDirectory)
        return 1;
    /* The on-disc directory IDs are one-based. */
    if (readDiscSectors(1, (gDiscDirectories - 1)[dir].sector, gDirectoryBuffer) != 1) {
        if (gCdDebug > 0)
            bootPrintf(gDirectoryReadError);
        return -1;
    }
    if (gCdDebug > 1)
        bootPrintf(gDirectoryHeader);
    p = gDirectoryBuffer;
    for (i = 0; i < 64 && p < gDirectoryBuffer + 2048 && *p; i++) {
        *(DiscWord *)&sector = *(DiscWord *)(p + 2);
        CdIntToPos(sector, &gDirectoryFiles[i].pos);
        *(DiscWord *)&gDirectoryFiles[i].size = *(DiscWord *)(p + 10);
        switch (i) {
        case 0:
            *(short *)gDirectoryFiles[0].name = gDirectoryDot;
            break;
        case 1:
            __builtin_memcpy((short *)gDirectoryFiles[1].name, &gDirectoryParent, 3);
            break;
        default:
            copyDiscBytes(gDirectoryFiles[i].name, p + 33, p[32]);
            gDirectoryFiles[i].name[p[32]] = 0;
        }
        if (gCdDebug > 1)
            bootPrintf(gDirectoryFormat, gDirectoryFiles[i].pos.minute, gDirectoryFiles[i].pos.second,
                       gDirectoryFiles[i].pos.frame, gDirectoryFiles[i].size, gDirectoryFiles[i].name);
        p += *p;
    }
    gCachedDirectory = dir;
    if (i < 64)
        gDirectoryFiles[i].name[0] = 0;
    if (gCdDebug > 1)
        bootPrintf(gDirectoryTotal, i);
    return 1;
}
