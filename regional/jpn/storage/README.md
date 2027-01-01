# Japanese memory cards and menu controls

After the [menu checks](../menus/README.md), run
`.venv/bin/python regional/jpn/storage/verify.py` from the project root.
The verifier uses GCC 2.6.3 at `-O2 -G0` with the menu address pins.
It independently links and compares the full body of each candidate.
The 30 matches in `build/reg-jstorage/exact.tsv` cover 4,640 bytes.

* MISSEL and TITTLE each have nine additional card functions. Formatting
  and erasing index the loaded flag as a pair of adjacent halfwords.
  Both synchronous and asynchronous transfers leave the buffer argument
  in the incoming stack slot. Save creation sums file sizes using a
  byte offset in increments of 40. The transfer path aliases the same
  filename so the compiler reloads its address after header creation.
* TITTLE and STOP each add the texture block upload and five CD control functions.
  The volume and mute controls each use a four-byte array. The fade
  routine loads each nonzero channel again before decrementing it.
  Track selection needs maspsx division expansion for the signed
  quotient and unsigned remainder.

## Parked

STOP and TITTLE still need the playlist update. TITTLE's `updateMenuPlaylist` begins at 0x80033E6C and spans 1,300
bytes before the next routine. The US source at `-O2 -G0` produces
1,324 bytes. The switch bounds checks, jump table addresses and
instruction schedules differ. The exact relocation search can find
unchanged bodies, but these internal changes require separate work.
