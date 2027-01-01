# Japanese TITTLE

After the Japanese secondary placement and [menu checks](../menus/README.md),
run `.venv/bin/python regional/jpn/title/verify.py`. The verifier independently
places and links 28 functions from the shared US title sources and compares
4,520 bytes with the disc. The output is `build/reg-jtitle/exact.tsv`.

* GCC 2.6.3 at `-O1 -G0` with the existing epilogue pass reproduces the
  card wrappers and slot validation. The audio setup stores its track list
  pointer at 0x80131664, four bytes above the original placement estimate.
* The script and animation paths enable the second scheduling pass and
  delayed branches. Several handlers store the next script position
  before the jump and assign the result in its delay slot. The four wait
  handlers fill the range from 0x8002AB84 to 0x8002AD74 between verified
  step and value handlers.
* The resource handler and both score transitions use GCC 2.7.2 with
  the same scheduling flags. These are matching compiler configurations.
  They do not establish which compiler produced the original executable.
* Campaign restore computes the controller base before the inner loop.
  The scheduling pass also moves byte stores ahead of index increments.

## Parked

Screen setup, camera initialization and object creation still have changed
instruction counts. The remaining script operations need different register
allocation or control flow in addition to the recurring delay-slot change.
The title script interpreter, settings menus, character expansion and drawing
paths require further regional source work. One tooling gap is finding
candidate placements when the final store and result load trade places
around a branch. An exact relocation-masked search cannot find this case.
