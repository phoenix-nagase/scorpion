# US function twins

LOADER is the best starting point for matching the remaining boot library
code. Of the 122 detected boot functions, 103 have strict twins in LOADER
covering 19,656 bytes. Five of these pairings are ambiguous. The 19 without
a twin are the 16 converted functions, startup, InitHeap and Exec.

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
| game | gamevs | 928 | 769 | 0 | 24 | 135 | 7 |
| game | stop | 632 | 391 | 0 | 82 | 159 | 31 |
| game | loader | 586 | 478 | 0 | 1 | 107 | 10 |
| game | movie | 381 | 340 | 0 | 4 | 37 | 10 |
| game | missel | 1075 | 663 | 1 | 18 | 393 | 24 |
| game | tittle | 805 | 573 | 0 | 3 | 229 | 8 |
| game | main | 122 | 91 | 0 | 0 | 31 | 5 |
| gamevs | stop | 632 | 389 | 0 | 83 | 160 | 31 |
| gamevs | loader | 586 | 479 | 0 | 1 | 106 | 10 |
| gamevs | movie | 381 | 340 | 0 | 4 | 37 | 10 |
| gamevs | missel | 1075 | 661 | 1 | 18 | 395 | 24 |
| gamevs | tittle | 805 | 572 | 0 | 4 | 229 | 8 |
| gamevs | main | 122 | 91 | 0 | 0 | 31 | 5 |
| stop | loader | 586 | 316 | 0 | 73 | 197 | 20 |
| stop | movie | 381 | 199 | 0 | 74 | 108 | 20 |
| stop | missel | 1075 | 400 | 1 | 82 | 592 | 33 |
| stop | tittle | 805 | 415 | 0 | 89 | 301 | 32 |
| stop | main | 122 | 67 | 0 | 13 | 42 | 5 |
| loader | movie | 381 | 345 | 0 | 5 | 31 | 10 |
| loader | missel | 1075 | 491 | 2 | 7 | 575 | 19 |
| loader | tittle | 805 | 483 | 1 | 4 | 317 | 19 |
| loader | main | 122 | 103 | 0 | 0 | 19 | 5 |
| movie | missel | 1075 | 350 | 2 | 3 | 720 | 20 |
| movie | tittle | 805 | 353 | 1 | 4 | 447 | 20 |
| movie | main | 122 | 93 | 0 | 0 | 29 | 5 |
| missel | tittle | 805 | 644 | 2 | 1 | 158 | 10 |
| missel | main | 122 | 91 | 0 | 0 | 31 | 5 |
| tittle | main | 122 | 91 | 0 | 0 | 31 | 5 |

## Reproduce

After `make verify`, run the first command for the full table or the second
for the individual boot matches against LOADER. Neither command writes
symbol names.

```sh
.venv/bin/python scripts/twins_report.py
.venv/bin/python tools/twins.py main --source loader --list
```
