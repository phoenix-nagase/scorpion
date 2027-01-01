# Japanese GPU library

After the secondary layout checks, run
`.venv/bin/python regional/jpn/gpu/verify.py` from the project root.
The verifier compares 36 complete functions per program. The 189 rows
in `build/reg-jgpu/exact.tsv` cover 44,512 bytes after excluding the
functions already verified by the baseline and GAMEVS checks under
the same names.

* ResetGraph clears the draw and display environments to zero. Image
  operations omit the US rectangle check. The display code reads the
  mode byte at offset 18 directly, without updating it from GetVideoMode.
* gpuEnqueue and gpuDrainQueue omit two waits on GPU status bit 28.
  This shortens each by 56 bytes and explains the shifted driver tail.
* DrawPrim and DrawOTag call the [debug routines](inspect.c) when
  debugging is enabled. The table walker submits individual primitives.
  The adjacent dump and size check use separate primitive name and size
  tables. These three functions add 984 bytes in each Japanese program.

The baseline can assign SetVideoMode to the 24 bytes at GetGraphType
plus 0x20. The same instructions implement DrawSyncCallback when the
two globals get the same address. The GPU queue loads this word as a
callback and calls it. The surrounding functions match as one contiguous
GPU unit. This establishes DrawSyncCallback and leaves the two US
video mode accessors and checkImageRect without Japanese counterparts
in this link.
