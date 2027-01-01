# VaderOS

A small 32-bit x86 operating system kernel, written from scratch as a **learning project**
to understand how an OS works from the first instruction after boot.

It is not meant for real use.

## Current state

- Boots via Multiboot (QEMU `-kernel` or GRUB)
- Higher-half kernel: paging maps the kernel at `0xC0000000`
- VGA text-mode terminal with scrolling and a hardware cursor

- Flat GDT with ring 0 code and data segments
- IDT with handlers that report CPU exceptions
- PIC remapped to vectors 32-47
- Interrupt-driven PS/2 keyboard with line editing
- PIT timer at 100 Hz with a millisecond sleep

Next: not decided yet.

## Requirements

- An `i686-elf` cross-compiler (`i686-elf-gcc`, `i686-elf-as`)
- `qemu-system-i386`
- `make`

## Build and run

```sh
make build    # build build/vaderos.elf
make run      # boot it in QEMU
make debug    # boot without rebooting on a crash, log exceptions to qemu.log
make clean    # remove build output
```

If your cross-compiler uses a different prefix or path:

```sh
make CROSS=/path/to/i686-elf-
```

## Layout

```
kernel/
├── arch/i386/   x86-specific code: boot, paging, GDT, IDT, PIC, linker script
├── core/        kernel_main
├── dev/         device drivers (VGA text, keyboard, timer)
├── lib/         freestanding helpers (strlen, …)
└── include/     shared headers
```

## License

MIT, see [LICENSE](LICENSE).
