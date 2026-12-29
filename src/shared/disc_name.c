int biosStrncmp(const char *, const char *, int);

int discNameMatches(const char *a, const char *b) {
    return !biosStrncmp(a, b, 12);
}
