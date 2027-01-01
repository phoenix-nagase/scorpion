# Japanese MISSEL

After the secondary layout checks, run
`.venv/bin/python regional/jpn/selection/verify.py` from the project root.
The [function inventory](functions.tsv) gives the Japanese address, name,
length, GCC profile and source stem under `src/missel`. The verifier
recompiles the US C with GCC 2.6.3 and `-G0`, places each function
independently and checks the entire linked body against the load image.
The 48 matches total 6,508 bytes.

* The line and box allocators have repeated instruction patterns.
  The linked pool addresses, calls and adjacent routines distinguish
  the candidates. The save wrappers also differ by call destination.
* [Scheduling](schedule.py) starts several state loads before stack
  allocation, changes the order of independent arguments and uses
  addition to double sprite coordinates. The `-return` profiles also
  run the [epilogue pass](../../../scripts/epilogue.py).
* [Additional addresses](symbols.tsv) come from the high and low
  relocation pairs. The packet pointer at 0x800A11B8 agrees with the
  [SDK data](../sdk/data.tsv). The text unit places its read-only data
  at 0x80023060.

* Five queue functions share a schedule that keeps the layer in the
  fourth argument register. Two shifts occupy load delays. The three
  key components combine after loading the object pointer.

## Parked

The mission route, map site and shop logic still differ internally.
For example, the map site routine at 0x80030418 compares the site index
with seven using a register comparison. The US compiler probe emits a
comparison with immediate eight and inverts the branch. Other mismatches
include callback delay slots and the register choices in object setup.
Multiple locations can satisfy a relocation-masked search. Check each
candidate against named globals and call destinations before counting it.
