.PHONY: all io

root = ../../../../..

io : gpio.c mmc.c dma.c
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c gpio.c \
		-o $(root)/obj/boot/BCM2835/drivers/io/gpio.o

	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c mmc.c \
		-o $(root)/obj/boot/BCM2835/drivers/io/mmc.o

	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c dma.c \
		-o $(root)/obj/boot/BCM2835/drivers/io/dma.o