.PHONY: all uart

root = ../../../../..

uart : uart.c pl011.c mini.c
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c pl011.c \
		-o $(root)/obj/boot/BCM2835/drivers/uart/pl011.o
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c mini.c \
		-o $(root)/obj/boot/BCM2835/drivers/uart/mini.o
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c uart.c \
		-o $(root)/obj/boot/BCM2835/drivers/uart/uart.o