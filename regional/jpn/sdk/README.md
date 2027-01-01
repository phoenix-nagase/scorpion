# Japanese secondary SDK checks

From the Scorpion root, build the [Japanese boot program](../main/README.md)
and generate the baseline layouts. The supplemental check reads those
layouts and writes only to `build/reg-jsdk/`.

```sh
for program in loader movie game gamevs stop missel tittle; do
    .venv/bin/python regional/secondary.py jpn "$program"
done
.venv/bin/python regional/jpn/sdk/verify.py
```

* The eleven Japanese boot CD and interrupt objects also match in all
  seven secondary programs. Each program links the same object code at
  its own addresses. The verifier fails if a whole function differs.
* [Data pins](data.tsv) give program, symbol and hexadecimal address.
  The pins come from matching high and low address relocations in
  otherwise identical routines. Global addresses in the Japanese
  graphics and sound libraries can be far from their US counterparts.
  This table describes individual addresses, without implying that
  adjacent storage has the US layout.
* For graphics units whose US small-data loads cannot reach these pins,
  try GCC 2.6.3 with `-O2 -G0`. Both link attempts compare complete
  functions against the Japanese load images. The probe links allow
  overlapping candidate sections. Only disjoint, byte-identical
  functions beyond the baseline appear in `exact.tsv`.

These are individual matches. A coordinated executable link still needs
regional object boundaries, the rest of the code and data layout.
The [GPU](../gpu/README.md), [geometry](../geometry/README.md) and
[sound](../sound/README.md) checks extend this pass. See the
[combined inventory](../README.md) for remaining differences.
