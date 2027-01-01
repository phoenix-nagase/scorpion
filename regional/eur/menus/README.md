# European menu code

Run `make verify-eur` to verify these programs as part of the complete
European build. The C totals below exclude assembly and alignment.

| Program | C functions | Matched bytes | Size change from US |
| --- | ---: | ---: | ---: |
| MISSEL | 1,023 | 294,828 | −36 |
| STOP | 607 | 131,200 | +36 |
| TITTLE | 761 | 194,788 | −84 |

STOP and TITTLE switch to PAL before resetting graphics. They set
the display rectangle to (2, 24, 256, 240), adding 36 bytes to each
initializer. TITTLE also changes the sequence tick mode and stops
callbacks before the final graphics reset.

MISSEL clears a 640 by 480 rectangle and sets the screen origin and
height during setup (+84 bytes). The map initializes labels after
clearing its backdrop (+16) and restores views three lines below the
top (+12). Stock selection skips three backdrop writes (−28).
The shop text delay, sound tick rate and shutdown order also change.

Both TITTLE and MISSEL write a one-frame memory card icon. Omitting
the two additional copies shortens the shared card header routine
by 120 bytes in each program.
