# Japanese boot program

Run from the Scorpion root after the US build and Japanese extraction.

```sh
bash tools/get_toolchain.sh 2.7.2-psx
make verify
.venv/bin/python tools/extract.py "/path/to/Japanese data track.bin"
.venv/bin/python regional/jpn/main/verify.py
```

The script rebuilds `build/reg-jmain/PSX.EXE` and compares both the load
image and the complete 38,912-byte file with the Japanese disc. The six
header fields after the territory string are specific to this file. Their
meaning is unresolved.

The 110 C functions cover 24,008 bytes. The remaining 428 text bytes
come from eight local ranges containing startup, BIOS calls, system
calls and alignment. The disc also supplies most initialized data.
The linker generates the service jump table and the initial boot and
queue variables from C. The US build supplies common SDK objects, which
are linked at Japanese addresses. The Japanese SDK variants use GCC
2.6.3 at -O2. The shared boot logic matches with GCC 2.7.2 at -O0,
-G0 and the branch, register and return scheduling in this project.
This combination reproduces the code without identifying a definitive
original toolchain.

The Japanese boot loop uses the same file count, request order, sector
skip and stack override as the US version. The callback state is 25
words in Japan. The interrupt stack has a separate top at 0x80022350,
while the US startup clears 0x419 words including its stack. The Japanese
disc library also has an alternate initialization path and installs
low-memory entry points for seeking, stopping, checking status and
synchronous reads. The initial call from the dispatcher still uses
`CdInit`.
