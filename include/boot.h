#ifndef BOOT_H
#define BOOT_H

#include "types.h"

typedef struct DiscPos {
    u8 minute, second, frame, track;
} DiscPos;

typedef struct DiscFile {
    DiscPos pos;
    u32 size;
    char name[16];
} DiscFile;

typedef struct BootFile {
    char *path;
    u32 value;
    u8 type;
} BootFile;

typedef struct FileEntry {
    u16 index;
    u16 unk2;
    u8 type;
    u16 sectors;
    u32 value;
    DiscPos pos;
} FileEntry;

typedef struct {
    volatile int program; /* FAKE(expr): retain the full word read before narrowing to u16 */
    char pad04[0x1BA];
    s16 movieSelector;
} BootState;

typedef struct {
    u32 pc, gp, text, textSize, data, dataSize, bss, bssSize;
    void *stack;
    int stackSize;
    u32 saved[5];
} Program;

extern BootState *gBootState;
extern BootFile gBootFiles[];
extern FileEntry *gFileIndex;
extern Program gPrograms[];
extern int gProgramStack[];
extern volatile u32 gRequestCount;
extern volatile u16 gRequestIds[]; /* FAKE(expr): preserve the mask on each file ID */
extern FileEntry *gDiscQueue[];

extern char fileNotFoundFormat[], discErrorMessage[], readErrorMessage[];

void buildFileIndex(BootFile *file, u32 count);
FileEntry *findFileEntry(u16 index);
int compareFilePositions(FileEntry *a, FileEntry *b);
void sortFileEntries(FileEntry **entries, int left, int right, int (*compare)(FileEntry *, FileEntry *));
void updateDiscQueue(void);
void readProgramHeaders(Program *programs);

void ResetCallback(void);
int CdInit(void);
void StopCallback(void);
void EnterCriticalSection(void);
int Exec(Program *, int, char **);
int bootPrintf(char *fmt, ...);
void biosExit(int code);
DiscFile *CdSearchFile(DiscFile *, char *);
int CdPosToInt(DiscPos *);
DiscPos *CdIntToPos(int, DiscPos *);
int CdSync(int, u8 *);
int CdControl(int, DiscPos *, u8 *);
int CdRead(int, u32, int);
int CdReadSync(int, u8 *);
int CdControlB(u8, u8 *, u8 *);
typedef void (*DiscCallback)(u8, u8 *);
DiscCallback setDiscCallback(DiscCallback callback);

#endif
