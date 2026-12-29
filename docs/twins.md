# US function twins

LOADER is the best starting point for matching the remaining boot library
code. Of the 123 detected boot functions, 104 have strict twins in LOADER
covering 19,652 bytes. Five of these pairings are ambiguous. The 19 without
a twin are the 16 boot-specific C functions, startup, InitHeap and Exec.
The strict matches include 85 shared C functions covering CD, callback
and interrupt handling.

CdSearchFile now matches at `0x800170E0` in boot and `0x80035E28` in LOADER.
The path table and directory readers also match in both programs.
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
| game | gamevs | 929 | 770 | 0 | 24 | 135 | 11 |
| game | stop | 633 | 392 | 0 | 82 | 159 | 35 |
| game | loader | 588 | 480 | 0 | 1 | 107 | 10 |
| game | movie | 382 | 342 | 0 | 4 | 36 | 10 |
| game | missel | 1076 | 664 | 1 | 18 | 393 | 28 |
| game | tittle | 806 | 574 | 0 | 3 | 229 | 12 |
| game | main | 123 | 93 | 0 | 0 | 30 | 5 |
| gamevs | stop | 633 | 390 | 0 | 83 | 160 | 35 |
| gamevs | loader | 588 | 481 | 0 | 1 | 106 | 10 |
| gamevs | movie | 382 | 342 | 0 | 4 | 36 | 10 |
| gamevs | missel | 1076 | 662 | 1 | 18 | 395 | 28 |
| gamevs | tittle | 806 | 573 | 0 | 4 | 229 | 12 |
| gamevs | main | 123 | 93 | 0 | 0 | 30 | 5 |
| stop | loader | 588 | 319 | 0 | 72 | 197 | 20 |
| stop | movie | 382 | 201 | 0 | 73 | 108 | 20 |
| stop | missel | 1076 | 401 | 1 | 82 | 592 | 36 |
| stop | tittle | 806 | 416 | 0 | 89 | 301 | 35 |
| stop | main | 123 | 68 | 0 | 13 | 42 | 5 |
| loader | movie | 382 | 348 | 0 | 4 | 30 | 10 |
| loader | missel | 1076 | 495 | 2 | 7 | 572 | 20 |
| loader | tittle | 806 | 488 | 1 | 3 | 314 | 20 |
| loader | main | 123 | 104 | 0 | 0 | 19 | 5 |
| movie | missel | 1076 | 353 | 2 | 3 | 718 | 21 |
| movie | tittle | 806 | 356 | 1 | 3 | 446 | 21 |
| movie | main | 123 | 94 | 0 | 0 | 29 | 5 |
| missel | tittle | 806 | 645 | 2 | 1 | 158 | 14 |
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
