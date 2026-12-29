#include "common.h"
#include "boot.h"

void pauseDisc(void) {
    while (!CdControlB(9, 0, 0)) {
    }
    setDiscCallback(0);
}

void swapFileEntries(FileEntry **entries, int a, int b) {
    FileEntry *tmp = entries[a];

    entries[a] = entries[b];
    entries[b] = tmp;
}

void sortFileEntries(FileEntry **entries, int left, int right, int (*compare)(FileEntry *, FileEntry *)) {
    int i;
    int last;

    if (left >= right) {
        return;
    }
    swapFileEntries(entries, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++) {
        if (compare(entries[i], entries[left]) < 0) {
            swapFileEntries(entries, ++last, i);
        }
    }
    swapFileEntries(entries, left, last);
    sortFileEntries(entries, left, last - 1, compare);
    sortFileEntries(entries, last + 1, right, compare);
}
