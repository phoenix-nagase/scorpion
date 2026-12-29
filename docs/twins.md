# US function twins

LOADER is the best starting point for matching the remaining boot library
code. Of the 123 detected boot functions, 104 have strict twins in LOADER
covering 19,652 bytes. Five of these pairings are ambiguous. The 19 without
a twin are the 16 boot-specific C functions, startup, InitHeap and Exec.
The strict matches include 86 shared C functions covering CD, callback
and interrupt handling.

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
| game | gamevs | 930 | 771 | 0 | 24 | 135 | 11 |
| game | stop | 634 | 395 | 0 | 81 | 158 | 35 |
| game | loader | 589 | 481 | 0 | 1 | 107 | 10 |
| game | movie | 383 | 343 | 0 | 4 | 36 | 10 |
| game | missel | 1077 | 667 | 1 | 17 | 392 | 28 |
| game | tittle | 807 | 577 | 0 | 2 | 228 | 12 |
| game | main | 123 | 93 | 0 | 0 | 30 | 5 |
| gamevs | stop | 634 | 393 | 0 | 82 | 159 | 35 |
| gamevs | loader | 589 | 482 | 0 | 1 | 106 | 10 |
| gamevs | movie | 383 | 343 | 0 | 4 | 36 | 10 |
| gamevs | missel | 1077 | 665 | 1 | 17 | 394 | 28 |
| gamevs | tittle | 807 | 576 | 0 | 3 | 228 | 12 |
| gamevs | main | 123 | 93 | 0 | 0 | 30 | 5 |
| stop | loader | 589 | 322 | 0 | 71 | 196 | 20 |
| stop | movie | 383 | 204 | 0 | 72 | 107 | 20 |
| stop | missel | 1077 | 402 | 1 | 82 | 592 | 36 |
| stop | tittle | 807 | 417 | 0 | 89 | 301 | 35 |
| stop | main | 123 | 68 | 0 | 13 | 42 | 5 |
| loader | movie | 383 | 349 | 0 | 4 | 30 | 10 |
| loader | missel | 1077 | 498 | 2 | 6 | 571 | 20 |
| loader | tittle | 807 | 491 | 1 | 2 | 313 | 20 |
| loader | main | 123 | 104 | 0 | 0 | 19 | 5 |
| movie | missel | 1077 | 356 | 2 | 2 | 717 | 21 |
| movie | tittle | 807 | 359 | 1 | 2 | 445 | 21 |
| movie | main | 123 | 94 | 0 | 0 | 29 | 5 |
| missel | tittle | 807 | 646 | 2 | 1 | 158 | 14 |
| missel | main | 123 | 93 | 0 | 0 | 30 | 5 |
| tittle | main | 123 | 93 | 0 | 0 | 30 | 5 |

## Reproduce

After `make verify`, run the first command for the full table or the second
for the individual boot matches against LOADER. Neither command writes
symbol names.

```sh
.venv/bin/python scripts/twins_report.py
.venv/bin/python tools/twins.py main --source loader --list
```
