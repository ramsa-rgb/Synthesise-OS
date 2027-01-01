# Synthesise OS
Synthesise OS

[![BCM2835 ARMv6](https://github.com/ramsa-rgb/Synthesise-OS/actions/workflows/makefile.yml/badge.svg)](https://github.com/ramsa-rgb/Synthesise-OS/actions/workflows/makefile.yml)

BCM2835 - QEMU
```
qemu-system-arm -M raspi0 -m 512M -cpu arm1176 -device loader,addr=0x8000,file=sdcard/SBOOT.img -device loader,addr=0x8000,cpu-num=0 -blockdev file,filename=sdcard.img,node-name=n0 -device sd-card,drive=n0 -monitor telnet:127.0.0.1:4444,server -d int
```

Memory Map - BCM2835
```
0x0000~0x8000 Reserved.
0x8000~0x48000 Bootloader - 4KiB
-- Free --
0x026e3000~0x026e4000 - Mailbox Buffer - 4KiB
0x026e4000~0x026e8000 - TTBR0
0x026e8000~0x026ec000 - TTBR1
0x026ec000~0x026f0000 - FIQ32 Stack - 16KiB
0x026f0000~0x026f4000 - IRQ32 Stack - 16KiB
0x026f4000~0x026f8000 - ABT32 Stack - 16KiB
0x026f8000~0x026fc000 - SVC32 Stack - 16KiB
0x026fc000~0x02700000 - UND32 Stack - 16KiB
0x02700000~0x02800000 - Kernel Stack - 1MiB
0x02800000~0x10000000 - Heap - 216MiB
```