.PHONY: all cpu

root = ../../../../..

cpu : interrupt.c
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c interrupt.c \
		-o $(root)/obj/boot/BCM2835/drivers/cpu/interrupt.o