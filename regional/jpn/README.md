# Japanese build and remaining work

Run [the regional checks](../../docs/roadmap.md#regional-checks) from the
repository root. `make verify-jpn` builds the complete [boot executable](main/README.md)
and compares individual functions in the seven secondary programs.
The secondary links allow overlapping candidate sections. Only whole,
byte-identical functions at disjoint addresses enter the totals.

| Program | Verified functions | Verified bytes | Open US references |
| --- | ---: | ---: | ---: |
| LOADER | 514 | 100,052 | 82 |
| MOVIE | 348 | 76,408 | 43 |
| GAME | 1,053 | 361,248 | 60 |
| GAMEVS | 892 | 271,976 | 46 |
| STOP | 546 | 105,656 | 97 |
| MISSEL | 799 | 182,772 | 286 |
| TITTLE | 606 | 115,596 | 210 |
| Total | 4,758 | 1,213,708 | 824 |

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
* `uncovered.tsv` lists 478 gaps by program and half-open Japanese
  address interval. The gaps cover the rest of each loaded image including
  Japanese-only code, data, assets and alignment. Program headers and
  cleared storage lie outside these ranges.

The next full links require regional section boundaries, resolved calls
and data addresses, and a consistent placement for every object. Counts
of US references cannot establish a Japanese completion percentage.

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
  TITTLE account for 496 open references, including library routines.
* The [SDK pass](sdk/README.md) resolves many library differences.
  GPU queue, display, sprite and sound functions still differ. Mapping
  can assign one address to distinct calls or shift all functions in a
  unit together when their sizes change independently. GAME and STOP
  also need a second placement pass that limits GP constraints to
  actual GP-relative relocations.
