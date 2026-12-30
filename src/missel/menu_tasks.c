typedef void (*SelectionCallback)();
extern SelectionCallback gSelectionCallbacks[72];
extern const char gCallbackFullMessage[], gBadCallbackMessage[];
extern int bootPrintf(const char *format, ...);

short registerMenuCallback(SelectionCallback callback) {
    unsigned int i;

    for (i = 0; i < 72; i++) {
        if (gSelectionCallbacks[i] == 0) {
            gSelectionCallbacks[i] = callback;
            return i;
        }
    }
    bootPrintf(gCallbackFullMessage);
    return -1;
}

int releaseMenuCallback(unsigned short i) {
    if (i < 72) {
        gSelectionCallbacks[i] = 0;
        return 1;
    } else {
        bootPrintf(gBadCallbackMessage);
        return -1;
    }
}

int gSelectionTaskCount = 0, gSelectionObjectCount = 0;
extern void sortSelectionTasks(void);
extern void runSelectionTasks(int);
extern void updateActiveTasks(void);
extern void collectSelectionItems(void);
extern void sortSelectionItems(void);
extern void drawSelectionItems(void);

void updateSelectionTasks(void) {
    gSelectionTaskCount = 0;
    sortSelectionTasks();
    runSelectionTasks(0);
    updateActiveTasks();
}

void renderSelectionItems(void) {
    gSelectionObjectCount = 0;
    collectSelectionItems();
    sortSelectionItems();
    drawSelectionItems();
}

void swapMenuWords(int *words, int i, int j) {
    int tmp = words[i];
    words[i] = words[j];
    words[j] = tmp;
}

void sortMenuWords(int *words, int left, int right, int (*compare)(int, int)) {
    int i;
    int last;

    if (left >= right) {
        return;
    }
    swapMenuWords(words, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++) {
        if (compare(words[i], words[left]) < 0) {
            last++;
            swapMenuWords(words, last, i);
        }
    }
    swapMenuWords(words, left, last);
    sortMenuWords(words, left, last - 1, compare);
    sortMenuWords(words, last + 1, right, compare);
}
