# Japanese geometry library

Run `.venv/bin/python regional/jpn/geometry/verify.py` from the project root
after generating the Japanese secondary layouts. The verifier compiles
with GCC 2.6.3 and `-G0`, preserving unit-specific flags. It checks the
symbol offsets, sizes and every linked byte of the 62 functions in
[functions.tsv](functions.tsv), totaling 22,280 bytes in GAME, GAMEVS,
MISSEL, STOP and TITTLE. LOADER and MOVIE have no corresponding open
geometry candidates. [Additional data addresses](symbols.tsv) come from
the load and store relocations and supplement the SDK pins.

* The box, line and polygon routines derive the drawing offset from
  the screen center and the clip base of the opposite buffer. This
  explains why reset and offset setup omit writes to the cached US
  offsets. Stop and title line drawing start 16 bytes past the initial
  estimates. The depth argument is narrowed when linking a packet.
* The coordinate transforms stop testing dirty flags at the root and
  start composition from the parent of the highest dirty node. The
  screen path also applies the view matrix. The shared source compiles
  once per path to keep internal jumps relative to each routine.
* The dimension, reset, ordering table, offset and clipping checks
  extend the [GAMEVS findings](../versus/README.md) to the other programs.

* The [sprite](gs_sort_sprite.c) and [rotated sprite](gs_rotated_sprite.c)
  routines occupy 440 and 1,336 bytes. Both calculate coordinates from
  the opposite buffer's clip base. In MISSEL the combined transform
  copies the world matrix before applying the view transform. OpenTMD
  passes object index zero to the reader.
* Three [depth cue routines](depth_cue.c) fill 404 bytes immediately
  before the axis-frame code in each of the five programs. Each calls
  the verified depth slope and offset setters. The range variant skips
  spans below 100. The names describe their calculations. The compiler
  uses the earlier assembler profile for the division overflow trap.

## Parked

The GAME candidate for `gsBackGT3` has only four bytes between
the verified fog and color routines.
The US rotation helper block also needs independent placement. Its
predicted GAME start at 0x8006F9DC already belongs to the CD library.
