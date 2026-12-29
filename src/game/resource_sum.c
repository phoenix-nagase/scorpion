#include "types.h"

extern int bootPrintf(const char *, ...);
extern char gResourceSumFormat[];

int sumResourceBytes(u8 *bytes, int n) {
    int i, sum;
    i = 0;
    sum = 0;
    while (i < n) {
        int value = bytes[i];
        i++;
        sum += value;
    }
    bootPrintf(gResourceSumFormat, sum);
    return sum;
}
