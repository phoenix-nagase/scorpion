# US function twins

LOADER shares most of the boot library. Of the 123 detected boot functions, 104 have strict twins in LOADER
covering 19,652 bytes. Five of these pairings are ambiguous. The 19 without
a twin are the 16 boot-specific C functions, startup, InitHeap and Exec.
These matches include the CD, callback and interrupt routines.

CdSearchFile now matches at `0x800170E0` in boot and `0x80035E28` in LOADER.
The path table and directory readers also match in both programs.
The 432-byte DMA helper at `0x800189EC` matches across all eight images.
The 2,736-byte function at `0x80017F3C` has a strict twin at `0x80036C84`.
Verify both links before propagating C. The unoptimized boot dispatcher
and the shared library code can have different compilation settings.

## Reading the table

Each row counts target functions once. The four match categories are
exclusive. Strict compares instructions after masking relocatable fields.
GP also permits a change in global addressing mode. Near uses Stagecoach's
similarity threshold of 0.90 on the remaining functions. Ambiguous counts
ties within the matches. Short wrappers can have identical instruction
patterns while calling different routines. Inspect call sites before
assigning names.

The direction matters. A target function can appear in multiple rows,
so adding rows would overcount shared code. The counts include SDK routines.
Function boundaries can move as the split improves.

| Source | Target | Target functions | Strict | GP | Near | Unmatched | Ambiguous |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| game | gamevs | 931 | 772 | 0 | 24 | 135 | 13 |
| game | stop | 636 | 397 | 0 | 81 | 158 | 37 |
| game | loader | 589 | 482 | 0 | 1 | 106 | 10 |
| game | movie | 384 | 346 | 0 | 3 | 35 | 10 |
| game | missel | 1078 | 668 | 1 | 17 | 392 | 30 |
| game | tittle | 809 | 579 | 0 | 2 | 228 | 14 |
| game | main | 123 | 94 | 0 | 0 | 29 | 5 |
| gamevs | stop | 636 | 395 | 0 | 82 | 159 | 37 |
| gamevs | loader | 589 | 483 | 0 | 1 | 105 | 10 |
| gamevs | movie | 384 | 346 | 0 | 3 | 35 | 10 |
| gamevs | missel | 1078 | 666 | 1 | 17 | 394 | 30 |
| gamevs | tittle | 809 | 578 | 0 | 3 | 228 | 14 |
| gamevs | main | 123 | 94 | 0 | 0 | 29 | 5 |
| stop | loader | 589 | 324 | 0 | 71 | 194 | 25 |
| stop | movie | 384 | 208 | 0 | 71 | 105 | 25 |
| stop | missel | 1078 | 404 | 1 | 82 | 591 | 42 |
| stop | tittle | 809 | 419 | 0 | 89 | 301 | 41 |
| stop | main | 123 | 69 | 0 | 13 | 41 | 9 |
| loader | movie | 384 | 351 | 0 | 3 | 30 | 10 |
| loader | missel | 1078 | 500 | 2 | 6 | 570 | 21 |
| loader | tittle | 809 | 494 | 1 | 2 | 312 | 21 |
| loader | main | 123 | 104 | 0 | 0 | 19 | 5 |
| movie | missel | 1078 | 360 | 2 | 1 | 715 | 22 |
| movie | tittle | 809 | 364 | 1 | 1 | 443 | 22 |
| movie | main | 123 | 95 | 0 | 0 | 28 | 5 |
| missel | tittle | 809 | 648 | 2 | 1 | 158 | 16 |
| missel | main | 123 | 94 | 0 | 0 | 29 | 5 |
| tittle | main | 123 | 94 | 0 | 0 | 29 | 5 |

## Reproduce

After `make verify`, run the first command for the full table or the second
for the individual boot matches against LOADER. Neither command writes
symbol names.

```sh
.venv/bin/python scripts/twins_report.py
.venv/bin/python tools/twins.py main --source loader --list
```
