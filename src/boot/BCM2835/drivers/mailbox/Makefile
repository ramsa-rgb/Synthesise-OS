.PHONY: all mailbox

root = ../../../../..

mailbox : mailbox.c
	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 \
		-c mailbox.c \
		-o $(root)/obj/boot/BCM2835/drivers/mailbox/mailbox.o