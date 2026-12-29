typedef struct {
    int id;
    int parent;
    int sector;
    char name[32];
} DiscDirectory;

DiscDirectory gDiscDirectories[128];
int biosStrcmp(const char *, const char *);

int findDirectory(int parent, char *name) {
    int i;

    for (i = 0; i < 128; i++) {
        if (!gDiscDirectories[i].parent) {
            break;
        }
        if (gDiscDirectories[i].parent == parent && !biosStrcmp(name, gDiscDirectories[i].name)) {
            return i + 1;
        }
    }
    return -1;
}
