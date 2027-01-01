cl = C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x86\cl.exe
link = C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x86\link.exe

BCM2835_SRC = src/boot/BCM2835
BCM2835_OBJ = obj/boot/BCM2835

BCM2835 : BCM2835_INIT BCM2835_BOOT

ifeq ("$(wildcard obj/boot)", "")
ifeq ($(OS), Windows_NT)
BCM2835_INIT : 
	-mkdir bin
	-mkdir sdcard\overlays

	-mkdir obj\boot\BCM2835\boot
	-mkdir obj\boot\BCM2835\drivers\io
	-mkdir obj\boot\BCM2835\drivers\memory
	-mkdir obj\boot\BCM2835\drivers\uart
	-mkdir obj\boot\BCM2835\drivers\etc
	-mkdir obj\boot\BCM2835\drivers\cpu
	-mkdir obj\boot\BCM2835\drivers\mailbox
else
BCM2835_INIT :
	-mkdir bin

	-mkdir sdcard
	-mkdir sdcard/overlays


	-mkdir obj
	-mkdir obj/boot
	-mkdir obj/boot/BCM2835
	-mkdir obj/boot/BCM2835/boot
	-mkdir obj/boot/BCM2835/drivers
	-mkdir obj/boot/BCM2835/drivers/io
	-mkdir obj/boot/BCM2835/drivers/memory
	-mkdir obj/boot/BCM2835/drivers/uart
	-mkdir obj/boot/BCM2835/drivers/etc
	-mkdir obj/boot/BCM2835/drivers/cpu
	-mkdir obj/boot/BCM2835/drivers/mailbox
endif
else
BCM2835_INIT : 
endif

BCM2835_BOOT :
	make -C src/boot/BCM2835/drivers/memory
	make -C src/boot/BCM2835/drivers/io
	make -C src/boot/BCM2835/drivers/uart
	make -C src/boot/BCM2835/drivers/etc
	make -C src/boot/BCM2835/drivers/cpu
	make -C src/boot/BCM2835/drivers/mailbox
	
    # UARTMODE가 0이면 PL011으로 동작
    # SDMMCMODE가 0이면 Arasan SDHCI으로 동작
	arm-none-eabi-gcc -DUARTMODE=0 -DSDMMCMODE=0 -O0 -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/BCM2835 -T linker.ld \
		$(BCM2835_SRC)/main.s $(BCM2835_SRC)/boot.c \
		$(BCM2835_OBJ)/drivers/io/gpio.o $(BCM2835_OBJ)/drivers/io/mmc.o $(BCM2835_OBJ)/drivers/io/dma.o \
		$(BCM2835_OBJ)/drivers/memory/memory.o $(BCM2835_OBJ)/drivers/memory/mmu.o \
		$(BCM2835_OBJ)/drivers/uart/pl011.o $(BCM2835_OBJ)/drivers/uart/mini.o $(BCM2835_OBJ)/drivers/uart/uart.o \
		$(BCM2835_OBJ)/drivers/etc/delay.o $(BCM2835_OBJ)/drivers/etc/math.o $(BCM2835_OBJ)/drivers/etc/string.o \
		$(BCM2835_OBJ)/drivers/cpu/interrupt.o \
		$(BCM2835_OBJ)/drivers/mailbox/mailbox.o \
		-o obj/boot/BCM2835/boot/SBOOT.img -lgcc

	arm-none-eabi-objcopy -I elf32-littlearm -O binary obj/boot/BCM2835/boot/SBOOT.img sdcard/SBOOT.img

X86 : X86_INIT X86_BOOT
	xorriso -as mkisofs -o "bin/Synthesise OS.iso" -iso-level 4 -r -J -eltorito-alt-boot -b boot/bios/boot.img -no-emul-boot -boot-load-size 8 -boot-info-table -eltorito-alt-boot -e boot/uefi/ESP.img -no-emul-boot iso/

ifeq ("$(wildcard obj/boot/x86)", "")
ifeq ($(OS), Windows_NT)
X86_INIT :
	-mkdir obj\boot\x86\uefi

	-mkdir iso\boot\uefi
	-mkdir iso\boot\bios
else
X86_INIT :
	-mkdir obj/boot/x86/uefi

	-mkdir iso
	-mkdir iso/boot
	-mkdir iso/boot/uefi
	-mkdir iso/boot/bios
endif
else
X86_INIT :
endif

X86_BOOT:
    # BIOS
	nasm -f bin src/boot/x86/bios/main.s -o iso/boot/bios/boot.img

    # UEFI
	$(cl) /Isrc/BOOT/UEFI /arch:IA32 /nologo /c /GS- /GR- /Oi- src/boot/x86/uefi/main.c /Foobj/boot/x86/uefi/main.obj
	$(link) /SUBSYSTEM:EFI_APPLICATION /ENTRY:EFI_MAIN /MACHINE:X86 /OUT:obj/boot/x86/uefi/BOOTIA32.EFI obj/boot/x86/uefi/main.obj

	del iso\BOOT\UEFI\ESP.img
	fsutil file createnew iso/BOOT/UEFI/ESP.img 10485760

	mkfs.vfat iso/BOOT/UEFI/ESP.img

	mmd -i iso/BOOT/UEFI/ESP.img ::/EFI
	mmd -i iso/BOOT/UEFI/ESP.img ::/EFI/BOOT
	mcopy -i iso/BOOT/UEFI/ESP.img obj/boot/x86/uefi/BOOTIA32.EFI ::/EFI/BOOT


ifeq ($(OS), Windows_NT)
clean:
	del obj\boot\BCM2835\*.* /F /Q
	del obj\boot\BCM2835\drivers\*.* /F /Q
	del obj\boot\BCM2835\drivers\io\*.* /F /Q
	del obj\boot\BCM2835\drivers\memory\*.* /F /Q
	del obj\boot\BCM2835\drivers\uart\*.* /F /Q
	del obj\boot\BCM2835\drivers\etc\*.* /F /Q
	del obj\boot\BCM2835\drivers\cpu\*.* /F /Q
	del obj\boot\BCM2835\drivers\mailbox\*.* /F /Q
	del obj\boot\x86\uefi\*.* /F /Q
	del iso\boot\bios\boot /F /Q
	del iso\boot\uefi\ESP.img /F /Q
else
clean:
	rm --force obj/boot/BCM2835/*.*
	rm --force obj/boot/BCM2835/drivers/*.*
	rm --force obj/boot/BCM2835/drivers/io/*.*
	rm --force obj/boot/BCM2835/drivers/memory/*.*
	rm --force obj/boot/BCM2835/drivers/uart/*.*
	rm --force obj/boot/BCM2835/drivers/etc/*.*
	rm --force obj/boot/BCM2835/drivers/cpu/*.*
	rm --force obj/boot/BCM2835/drivers/mailbox/*.*
	rm --force iso/boot/bios/boot
	rm --force iso/boot/uefi/ESP.img
endif
