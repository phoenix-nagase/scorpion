#include "boot.h"

extern int gCachedDiscId, gDiscId, gCdDebug;
extern char gPathDepthError[], gBadPathError[], gReadDirectoryError[], gSearchNameFormat[], gNameFoundFormat[], gNameMissingFormat[];
DiscFile gDirectoryFiles[64];
int readDiscPathTable(void);
int findDirectory(int, char *);
int readDiscDirectory(int);
int discNameMatches(const char *, const char *);

DiscFile *CdSearchFile(DiscFile *out, char *path) {
    char name[32];
    char *src, *dst;
    int depth;
    int dir;
    DiscFile *file;

    if (gCachedDiscId != gDiscId) {
        while (!readDiscPathTable()) {
        }
        gCachedDiscId = gDiscId;
    }
    dir = 1;
    if (*path != '\\') {
        return 0;
    }
    name[0] = 0;
    src = path;
    for (depth = 0; depth < 8; depth++) {
        dst = name;
        while (*src != '\\') {
            if (!*src) {
                goto found; /* FAKE(goto): stop scanning at the final component */
            }
            *dst++ = *src++;
        }
        if (!*src) {
            break;
        }
        src++;
        *dst = 0;
        dir = findDirectory(dir, name);
        if (dir == -1) {
            name[0] = 0;
            break;
        }
    }
found:
    if (depth >= 8) {
        if (gCdDebug > 0) {
            bootPrintf(gPathDepthError, path, depth);
        }
        return 0;
    }
    if (!name[0]) {
        if (gCdDebug > 0) {
            bootPrintf(gBadPathError, path);
        }
        return 0;
    }
    *dst = 0;
    if (!readDiscDirectory(dir)) {
        if (gCdDebug > 0) {
            bootPrintf(gReadDirectoryError);
        }
        return 0;
    }
    if (gCdDebug > 1) {
        bootPrintf(gSearchNameFormat, name);
    }
    for (depth = 0; depth < 64; depth++) {
        if (!gDirectoryFiles[depth].name[0]) {
            break;
        }
        if (discNameMatches(gDirectoryFiles[depth].name, name)) {
            if (gCdDebug > 1) {
                bootPrintf(gNameFoundFormat, name);
            }
            file = &gDirectoryFiles[depth];
            *out = *file;
            return file;
        }
    }
    if (gCdDebug > 0) {
        bootPrintf(gNameMissingFormat, name);
    }
    return 0;
}
