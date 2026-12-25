.PHONY: all memory

root = ../../../../..

memory : memory.c mmu.c
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c memory.c \
		-o $(root)/obj/boot/BCM2835/drivers/memory/memory.o
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c mmu.c \
		-o $(root)/obj/boot/BCM2835/drivers/memory/mmu.o