.PHONY: all etc

root = ../../../../..

etc : delay.c string.c math.c
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c delay.c \
		-o $(root)/obj/boot/BCM2835/drivers/etc/delay.o

	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c string.c \
		-o $(root)/obj/boot/BCM2835/drivers/etc/string.o

	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c math.c \
		-o $(root)/obj/boot/BCM2835/drivers/etc/math.o