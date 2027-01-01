# Japanese build and remaining work

Run [the regional checks](../../docs/roadmap.md#regional-checks) from the
repository root. `make verify-jpn` builds the complete [boot executable](main/README.md)
and compares individual functions in the seven secondary programs.
The secondary links allow overlapping candidate sections. Only whole,
byte-identical functions at disjoint addresses enter the totals.

| Program | Verified functions | Verified bytes | Open US references |
| --- | ---: | ---: | ---: |
| LOADER | 548 | 108,856 | 51 |
| MOVIE | 381 | 85,108 | 13 |
| GAME | 1,101 | 375,436 | 18 |
| GAMEVS | 927 | 283,532 | 17 |
| STOP | 601 | 119,168 | 48 |
| MISSEL | 926 | 208,064 | 165 |
| TITTLE | 720 | 138,552 | 102 |
| Total | 5,204 | 1,318,716 | 414 |

Of these matches, 243 are [reviewed assembly](runtime.py) covering
2,904 bytes. Each entry stub is assembled with the regional GP and main
address. Other wrappers must match the US build at the predicted location
or occur exactly once in the Japanese image. The US reset-entry and
VSync printf wrappers lack a matching copy in each program.

The [report](report.py) writes three local inventories in `build/reg-jpn/`.

* `exact.tsv` gives program, Japanese address, decimal length, symbol
  and kind. The report rejects overlapping spans and duplicate names.
* `parked.tsv` gives program, US address, symbol, baseline result and
  candidate object. For assembly the object is only the preceding C unit.
  Some US functions have no Japanese equivalent.
* `uncovered.tsv` lists 389 gaps by program and half-open Japanese
  address interval. The gaps cover the rest of each loaded image including
  Japanese-only code, data, assets and alignment. Program headers and
  cleared storage lie outside these ranges.

The next full links require regional section boundaries, resolved calls
and data addresses, and a consistent placement for every object. Counts
of US references cannot establish a Japanese completion percentage.

## Library checks

* The [GPU check](gpu/README.md) verifies 36 functions per program.
  Three debugging routines per program have no US entry. The callback
  setter replaces an earlier video-mode identification at the same
  address. Both setters have the same instructions, but the GPU queue
  calls the stored pointer.
* The [sound check](sound/README.md) verifies initialization, timing,
  shutdown and voice allocation. Japanese timer events go directly to
  the sequence callback. The US tick wrappers remain open.
* The [geometry check](geometry/README.md) verifies 62 functions including
  both sprite paths and three depth-cue functions in each of five programs.
  The depth routines occupy previously unidentified 404-byte intervals.
* [MISSEL](selection/README.md) adds 48 matches including object queues
  and scene allocation. [TITTLE](title/README.md) adds 28 matches in the
  title, animation and save paths. The [storage pass](storage/README.md)
  recovers nine card routines per program plus shared STOP and TITTLE
  texture upload and CD controls.
* Stagecoach now records competing direct call destinations in
  `build/regions/jpn/<program>/conflicts.tsv`. Columns are the US
  callee, Japanese candidate and evidence weight. The linker probe
  uses uncontested calls and reviewed exceptions. LOADER locates
  `InitGeom` independently from its complete instruction sequence.

## Parked differences

* [LOADER and MOVIE](playback/README.md) still have 41 and four
  game-specific candidates respectively. Start with the changed screen
  logic and the movie playback loop.
* [GAME](flight/verify.py) compiles 14 variants for mission setup, pause,
  frame order, horizon, sound and HUD. The Japanese mission loop omits
  the US `initEndingText` call. Its estimated target aliases another
  function. The 444 bytes between 0x800261C4 and 0x80026380 replace
  the 540-byte US `drawEndingText` candidate. Stack usage and the text
  loop differ, so relocation alone cannot recover this routine.
* [GAMEVS](versus/README.md) needs a Japanese disc and texture loading
  path. The US wide-number candidate overlaps a verified HUD function.
* [STOP, MISSEL and TITTLE](menus/README.md) need separate layouts for
  object initialization, route drawing and screen setup. MISSEL and
  TITTLE account for 267 open references, including library routines.
* After the [SDK pass](sdk/README.md), rotation helpers
  still need independent placements. The masked `makeMatrixXYZ`
  candidates in GAME and GAMEVS land on the verified `RotMatrix` bodies.
  The Japanese CD polling path goes straight into `cdFetchSector`
  without the US `cdWaitDma` entry there. The estimated `getCallbackState`
  slot is occupied by `getInterruptMask` in MOVIE.
