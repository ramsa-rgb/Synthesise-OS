# Synthesise OS
Synthesise OS

[![BCM2835 ARMv6](https://github.com/ramsa-rgb/Synthesise-OS/actions/workflows/makefile.yml/badge.svg)](https://github.com/ramsa-rgb/Synthesise-OS/actions/workflows/makefile.yml)

BCM2835 - QEMU
```
qemu-system-arm -M raspi0 -m 512M -cpu arm1176 -device loader,addr=0x8000,file=sdcard/SBOOT.img -device loader,addr=0x8000,cpu-num=0 -blockdev file,filename=sdcard.img,node-name=n0 -device sd-card,drive=n0 -monitor telnet:127.0.0.1:4444,server -d int
```