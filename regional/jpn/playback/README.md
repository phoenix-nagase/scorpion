# Japanese LOADER and MOVIE

After building the Japanese secondary layouts, run
`.venv/bin/python regional/jpn/playback/verify.py` from the repository root.
The verifier uses GCC 2.6.3 with G0. It places each candidate independently
using its compiled symbol offset and checks its full length against the
local image. This permits internal jumps to relocate even when earlier
functions in the same source unit still differ. This is a function check,
not a whole-program link. Only successful runs write
`build/reg-jplayback/exact.tsv`.

The manifest lists program, function, source stem, compiler profile,
Japanese address and byte length. The verifier defines the profiles and
records the small instruction scheduling changes. All 48 functions
(5,476 bytes) pass. The two DCT callback wrappers moved to the vicinity
of the disc routines, away from the other DCT wrappers.

## Parked work

GCC 2.6.3 and 2.7.2 probes with O1, O2 and alternate scheduler settings
left 41 LOADER functions and four MOVIE functions in the game-specific
units. LOADER text rendering, frame setup, screen logic, queue handling,
actor projection and flight routines still have instruction differences
after allowing for address shifts. Some of the generated symbol estimates
also conflate distinct functions such as InitGeom and ResetGraph.

In MOVIE the main routine skips the US video mode call. The call to
playMovie puts its actual entry at 80023B4C, and the next routine starts
at 80023E8C. The US function still differs after that correction.
uploadMovieSlice spans 80024060–8002420C and getMovieChunk spans
800242CC–800244BC (exclusive ends). Both require additional work on
instruction selection and register allocation inside the routines.
