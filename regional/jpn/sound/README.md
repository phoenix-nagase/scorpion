# Japanese sound SDK

After preparing the Japanese secondary layouts, run
`.venv/bin/python regional/jpn/sound/verify.py` from the repository root.
The check builds five C units with GCC 2.6.3 at `-O2 -G0`. Each program
uses a separate link with fixed event and storage addresses. The verifier
checks symbol starts, lengths and complete function bytes. All six
functions match in each of the seven programs.

| Function | Bytes per program |
| --- | ---: |
| initSoundRegisters | 316 |
| setSoundTickMode | 192 |
| initializeSound | 780 |
| stopSoundTick | 236 |
| closeSoundDriver | 32 |
| chooseVoice | 584 |

GAMEVS already counts `closeSoundDriver` in its [own check](../versus/README.md).
The resulting `build/reg-jsound/exact.tsv` therefore adds 41 matches
and 14,948 bytes to the joint inventory.

The Japanese mode switch treats values from four up as explicit rates.
Mode one can run the sequence callback from VSync. The timer path opens
a BIOS event with the same callback. Shutdown uses the saved event
handle and the BIOS wrappers with selectors 0x0D and 0x09 in that order.
The voice allocator searches for an unused silent channel before a
second pass comparing idle and active candidates separately.

## Remaining US references

The US `soundTick` and `soundHalfTick` wrappers have no established
Japanese counterparts. In all seven programs the Japanese timer event
points directly to `advanceSequences`. BIOS wrappers follow
`closeSoundDriver` where the US code has the two tick routines.
Leave these 14 US references open until the full regional layouts
establish which functions are absent.
