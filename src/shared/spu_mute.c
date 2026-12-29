extern int spuControl(int, unsigned, void *);

void setLoaderSpuMode(int muted) {
    spuControl(0, 1, (void *)(muted & 255));
}
