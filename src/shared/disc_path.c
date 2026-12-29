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
extern char gVolumeReadError[], gVolumeIdentifier[], gBadVolumeError[], gPathTableReadError[];
extern char gPathTableHeader[], gPathTableFormat[], gPathTableTotal[];
int readDiscSectors(int, int, void *);
int biosStrncmp(const char *, const char *, int);
void copyDiscBytes(void *, const void *, int);

int readDiscPathTable(void) {
    int sector;
    u8 *p;
    int i;

    if (readDiscSectors(1, 16, gDirectoryBuffer) != 1) {
        if (gCdDebug > 0)
            bootPrintf(gVolumeReadError);
        return 0;
    }
    if (biosStrncmp((char *)gDirectoryBuffer + 1, gVolumeIdentifier, 5)) {
        if (gCdDebug > 0)
            bootPrintf(gBadVolumeError);
        return 0;
    }
    *(DiscWord *)&sector = *(DiscWord *)(gDirectoryBuffer + 140);
    if (readDiscSectors(1, sector, gDirectoryBuffer) != 1) {
        if (gCdDebug > 0)
            bootPrintf(gPathTableReadError, sector);
        return 0;
    }
    if (gCdDebug > 1)
        bootPrintf(gPathTableHeader);
    p = gDirectoryBuffer;
    for (i = 0; i < 128 && p < gDirectoryBuffer + 2048 && *p; i++) {
        *(DiscWord *)&gDiscDirectories[i].sector = *(DiscWord *)(p + 2);
        gDiscDirectories[i].parent = p[6];
        gDiscDirectories[i].id = i + 1;
        copyDiscBytes(gDiscDirectories[i].name, p + 8, *p);
        gDiscDirectories[i].name[*p] = 0;
        {
            int len = *p;
            p += len + 8 + (len & 1);
        }
        if (gCdDebug > 1)
            bootPrintf(gPathTableFormat, gDiscDirectories[i].sector, gDiscDirectories[i].id,
                       gDiscDirectories[i].parent, gDiscDirectories[i].name);
    }
    if (i < 128)
        gDiscDirectories[i].parent = 0;
    gCachedDirectory = 0;
    if (gCdDebug > 1)
        bootPrintf(gPathTableTotal, i);
    return 1;
}
