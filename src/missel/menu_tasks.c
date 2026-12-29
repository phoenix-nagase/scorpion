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
extern void func_80029E98(void);
extern void func_80029F48(int);
extern void func_8002AA44(void);
extern void func_8002B178(void);
extern void func_8002AAF4(void);
extern void func_8002C80C(void);

void func_8002D0E4(void) {
    gSelectionTaskCount = 0;
    func_80029E98();
    func_80029F48(0);
    func_8002AA44();
}

void func_8002D118(void) {
    gSelectionObjectCount = 0;
    func_8002B178();
    func_8002AAF4();
    func_8002C80C();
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
