.PHONY: all io

root = ../../../../..

io : gpio.c mmc.c dma.c
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/ARMv6 \
		-c gpio.c \
		-o $(root)/obj/boot/ARMv6/drivers/io/gpio.o

	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/ARMv6 \
		-c mmc.c \
		-o $(root)/obj/boot/ARMv6/drivers/io/mmc.o

	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/ARMv6 \
		-c dma.c \
		-o $(root)/obj/boot/ARMv6/drivers/io/dma.o