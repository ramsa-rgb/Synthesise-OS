all : ARMv6 X86

cl = C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x86\cl.exe
link = C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x86\link.exe

ARMv6_SRC = src/boot/ARMv6
ARMv6_OBJ = obj/boot/ARMv6

ifeq ($(OS), Windows_NT)
ARMv6 : ARMv6_INIT ARMv6_BOOT
	copy "sdcard\*.*" F:\ /Y
else
ARMv6 : ARMv6_INIT ARMv6_BOOT
endif

ifeq ("$(wildcard obj/boot)", "")
ifeq ($(OS), Windows_NT)
ARMv6_INIT : 
	-mkdir bin
	-mkdir sdcard
	-mkdir sdcard\overlays

	-mkdir obj
	-mkdir obj\boot
	-mkdir obj\boot\ARMv6

	-mkdir obj\boot\ARMv6\drivers
	-mkdir obj\boot\ARMv6\drivers\io
	-mkdir obj\boot\ARMv6\drivers\memory
	-mkdir obj\boot\ARMv6\drivers\uart
	-mkdir obj\boot\ARMv6\drivers\etc
else
ARMv6_INIT :
	-mkdir bin
	-mkdir sdcard
	-mkdir sdcard/overlays

	-mkdir obj
	-mkdir obj/boot
	-mkdir obj/boot/ARMv6

	-mkdir obj/boot/ARMv6/drivers
	-mkdir obj/boot/ARMv6/drivers/io
	-mkdir obj/boot/ARMv6/drivers/memory
	-mkdir obj/boot/ARMv6/drivers/uart
	-mkdir obj/boot/ARMv6/drivers/etc
endif
else
ARMv6_INIT : 
endif

ARMv6_BOOT :
	make -C src/boot/ARMv6/drivers/memory
	make -C src/boot/ARMv6/drivers/io
	make -C src/boot/ARMv6/drivers/uart
	make -C src/boot/ARMv6/drivers/etc

	arm-none-eabi-gcc -mlittle-endian -mcpu=arm1176jzf-s -mfpu=vfpv2 -mfloat-abi=hard -nostdlib --sysroot=src/boot/ARMv6 -T linker.ld \
		$(ARMv6_SRC)/main.s $(ARMv6_SRC)/boot.c \
		$(ARMv6_OBJ)/drivers/io/gpio.o $(ARMv6_OBJ)/drivers/io/mmc.o $(ARMv6_OBJ)/drivers/io/dma.o \
		$(ARMv6_OBJ)/drivers/memory/memory.o $(ARMv6_OBJ)/drivers/memory/mmu.o \
		$(ARMv6_OBJ)/drivers/uart/pl011.o $(ARMv6_OBJ)/drivers/uart/mini.o $(ARMv6_OBJ)/drivers/uart/uart.o \
		$(ARMv6_OBJ)/drivers/etc/delay.o $(ARMv6_OBJ)/drivers/etc/math.o $(ARMv6_OBJ)/drivers/etc/string.o \
		-o sdcard/SBOOT.img -lgcc


X86 : X86_INIT X86_BOOT
	xorriso -as mkisofs -o "bin/Synthesise OS.iso" -iso-level 4 -r -J -eltorito-alt-boot -b boot/bios/boot -no-emul-boot -boot-load-size 8 -boot-info-table -eltorito-alt-boot -e boot/uefi/ESP.img -no-emul-boot iso/

ifeq ("$(wildcard obj/boot/x86)", "")
ifeq ($(OS), Windows_NT)
X86_INIT :
	-mkdir obj\boot\x86
	-mkdir obj\boot\x86\uefi
else
X86_INIT :
	-mkdir obj/boot/x86
	-mkdir obj/boot/x86/uefi
endif
else
X86_INIT :
endif

X86_BOOT:
    # BIOS
	nasm -f bin src/boot/x86/bios/main.s -o iso/boot/bios/boot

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
	del obj\boot\ARMv6\*.* /F /Q
	del obj\boot\ARMv6\drivers\*.* /F /Q
	del obj\boot\ARMv6\drivers\io\*.* /F /Q
	del obj\boot\ARMv6\drivers\memory\*.* /F /Q
	del obj\boot\ARMv6\drivers\uart\*.* /F /Q
	del obj\boot\ARMv6\drivers\etc\*.* /F /Q
	del obj\boot\x86\uefi\*.* /F /Q
else
clean:
	rm --force obj\boot\ARMv6\*.*
	rm --force obj\boot\ARMv6\drivers\*.*
	rm --force obj\boot\ARMv6\drivers\io\*.*
	rm --force obj\boot\ARMv6\drivers\memory\*.*
	rm --force obj\boot\ARMv6\drivers\uart\*.*
	rm --force obj\boot\ARMv6\drivers\etc\*.*
endif
