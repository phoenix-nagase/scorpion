# Japanese geometry library

Run `.venv/bin/python regional/jpn/geometry/verify.py` from the project root
after generating the Japanese secondary layouts. The verifier compiles
with GCC 2.6.3 and `-G0`, preserving unit-specific flags. It checks the
symbol offsets, sizes and every linked byte of the 35 functions in
[functions.tsv](functions.tsv), totaling 10,580 bytes in GAME, GAMEVS,
MISSEL, STOP and TITTLE. LOADER and MOVIE have no corresponding open
geometry candidates. [Additional data addresses](symbols.tsv) come from
the load and store relocations and supplement the SDK pins.

* The box, line and polygon routines derive the drawing offset from
  the screen center and the clip base of the opposite buffer. This
  explains why reset and offset setup omit writes to the cached US
  offsets. Stop and title line drawing start 16 bytes past the initial
  estimates. The depth argument is narrowed when linking a packet.
* Both coordinate transforms stop testing dirty flags at the root and
  start composition from the parent of the highest dirty node. The
  screen path also applies the view matrix. The shared source compiles
  once per path to keep internal jumps relative to each routine.
* The dimension, reset, ordering table, offset and clipping checks
  extend the [GAMEVS findings](../versus/README.md) to the other programs.

## Parked

The sprite paths also load the buffer index and center. The Japanese
GAME sprite routine at 0x8005A198 occupies 440 bytes and its rotated
counterpart at 0x8005CFD0 has 1,336 bytes before the next verified
function. Their packet assembly and register allocation still differ.
The GAME candidate for `gsBackGT3` has only four bytes between
the verified fog and color routines.
The US rotation helper block also needs independent placement. Its
predicted GAME start at 0x8006F9DC already belongs to the CD library.
