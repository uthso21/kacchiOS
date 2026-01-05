# kacchiOS

Tiny 32-bit x86 toy OS with a minimal kernel, serial I/O, cooperative scheduling, and a bundled test harness.

## Layout
- docs/ — reports and checklist PDFs
- video/ — demo video
- src/ — kernel sources, linker script, and Makefile
- test/ — test.c and test result notes

## Build
1) Install deps: `gcc` (with 32-bit multilib), `ld`, `as`, `qemu-system-i386`.
2) Build from the source tree:
	```sh
	cd src
	make
	```
	Outputs `kernel.elf` in src/.

## Run
- Serial-only: `cd src && make run`
- VGA console: `cd src && make run-vga`

## Debug
Start QEMU and wait for GDB:
```sh
cd src
make debug
```
Then in another terminal:
```sh
gdb -ex "target remote localhost:1234" -ex "symbol-file kernel.elf"
```

## Clean
```sh
cd src
make clean
```