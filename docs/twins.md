# US function twins

LOADER is the best starting point for matching the remaining boot library
code. Of the 122 detected boot functions, 103 have strict twins in LOADER
covering 19,656 bytes. Five of these pairings are ambiguous. The 19 without
a twin are the 16 boot-specific C functions, startup, InitHeap and Exec.
The strict matches include 35 shared C functions covering CD, callback
and interrupt handling.

Start with CdSearchFile at `0x800170E0` in boot and `0x80035E28` in LOADER.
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
| game | loader | 586 | 479 | 0 | 1 | 106 | 10 |
| game | movie | 381 | 341 | 0 | 4 | 36 | 10 |
| game | missel | 1076 | 664 | 1 | 18 | 393 | 28 |
| game | tittle | 806 | 574 | 0 | 3 | 229 | 12 |
| game | main | 122 | 92 | 0 | 0 | 30 | 5 |
| gamevs | stop | 633 | 390 | 0 | 83 | 160 | 35 |
| gamevs | loader | 586 | 480 | 0 | 1 | 105 | 10 |
| gamevs | movie | 381 | 341 | 0 | 4 | 36 | 10 |
| gamevs | missel | 1076 | 662 | 1 | 18 | 395 | 28 |
| gamevs | tittle | 806 | 573 | 0 | 4 | 229 | 12 |
| gamevs | main | 122 | 92 | 0 | 0 | 30 | 5 |
| stop | loader | 586 | 317 | 0 | 73 | 196 | 20 |
| stop | movie | 381 | 200 | 0 | 74 | 107 | 20 |
| stop | missel | 1076 | 401 | 1 | 82 | 592 | 36 |
| stop | tittle | 806 | 416 | 0 | 89 | 301 | 35 |
| stop | main | 122 | 68 | 0 | 13 | 41 | 5 |
| loader | movie | 381 | 345 | 0 | 5 | 31 | 10 |
| loader | missel | 1076 | 493 | 2 | 7 | 574 | 20 |
| loader | tittle | 806 | 485 | 1 | 4 | 316 | 20 |
| loader | main | 122 | 103 | 0 | 0 | 19 | 5 |
| movie | missel | 1076 | 352 | 2 | 3 | 719 | 21 |
| movie | tittle | 806 | 355 | 1 | 4 | 446 | 21 |
| movie | main | 122 | 93 | 0 | 0 | 29 | 5 |
| missel | tittle | 806 | 645 | 2 | 1 | 158 | 14 |
| missel | main | 122 | 92 | 0 | 0 | 30 | 5 |
| tittle | main | 122 | 92 | 0 | 0 | 30 | 5 |

## Reproduce

After `make verify`, run the first command for the full table or the second
for the individual boot matches against LOADER. Neither command writes
symbol names.

```sh
.venv/bin/python scripts/twins_report.py
.venv/bin/python tools/twins.py main --source loader --list
```
