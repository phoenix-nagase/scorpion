# Japanese GAMEVS

After building the US objects and running the [Japanese SDK checks](../sdk/README.md),
run this command from the project root.

```sh
.venv/bin/python regional/jpn/versus/verify.py
```

The verifier builds local variants in `build/reg-jversus/` and compares each
complete function with the Japanese load image. The 21 additional matches
in `exact.tsv` cover 8,220 bytes. Only those spans count. Some SDK objects
have unmatched prefixes that overlap other candidate sections in the probe.

* Eight game functions cover shutdown, round selection, frame setup, radar
  and the four-digit HUD. The radar writes X without adding the previous
  sprite coordinate. The HUD shares the European conversion paths.
* Thirteen library functions include a contiguous 1,376-byte GPU driver
  tail beginning at `800422D0`. The Japanese graphics setup uses absolute
  accesses for globals that the US SDK addresses through GP. Neither reset
  nor draw offset update writes the two US offset globals.

## Parked

The US wide-number candidate lands on the already matched `drawHudNumber`.
The 788-byte region after `horizontalDistance` contains three other routines.
At `8003DBA0` the code calls `CdControl`, `CdRead` and `CdReadSync`.
The caller at `8003DC50` is itself called by the routine at `8003DD80`,
which also calls `loadTexturePack`. Recover this Japanese loading path
separately. Its function boundaries differ from the US program.

The [GPU](../gpu/README.md) and [sound](../sound/README.md) passes
now cover queue, display and sound setup. Rotated sprites remain open. Testing GCC 2.7.2-psx with `-O1` and `-O2` at
`-G0` against alternate placements yielded no additional matches over
2.6.3-psx. For further checks, keep per-unit flags such as `-mips2` on
`gs_view_clip` when changing the small-data limit.
