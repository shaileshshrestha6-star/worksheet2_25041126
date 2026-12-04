
CC = gcc
AS = nasm

CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector -fno-builtin -Wall -Wextra -c

all: os.iso

source/loader.o: source/loader.asm
	$(AS) -f elf $< -o $@

source/kmain.o: source/kmain.c
	$(CC) $(CFLAGS) $< -o $@

kernel.elf: source/loader.o source/kmain.o source/io.o drivers/frame_buffer.o drivers/pic.o drivers/keyboard.o drivers/input.o drivers/terminal.o drivers/interrupts.o source/interrupts.o source/link.ld
	ld -T source/link.ld -melf_i386 source/loader.o source/kmain.o source/io.o drivers/frame_buffer.o drivers/pic.o drivers/keyboard.o drivers/input.o drivers/terminal.o drivers/interrupts.o source/interrupts.o -o kernel.elf

os.iso: kernel.elf iso/boot/grub/menu.lst iso/boot/grub/stage2_eltorito
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

clean:
	rm -f source/*.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run clean


source/io.o: source/io.asm
	$(AS) -f elf $< -o $@

drivers/frame_buffer.o: drivers/frame_buffer.c drivers/frame_buffer.h source/io.h
	$(CC) $(CFLAGS) $< -o $@

drivers/pic.o: drivers/pic.c drivers/pic.h drivers/types.h source/io.h
	$(CC) $(CFLAGS) $< -o $@

drivers/interrupts.o: drivers/interrupts.c drivers/interrupts.h drivers/pic.h drivers/frame_buffer.h source/io.h
	$(CC) $(CFLAGS) $< -o $@

source/interrupts.o: source/interrupts.asm
	$(AS) -f elf $< -o $@

drivers/keyboard.o: drivers/keyboard.c drivers/keyboard.h source/io.h
	$(CC) $(CFLAGS) $< -o $@

drivers/input.o: drivers/input.c drivers/input.h
	$(CC) $(CFLAGS) $< -o $@

drivers/terminal.o: drivers/terminal.c drivers/terminal.h drivers/input.h drivers/frame_buffer.h
	$(CC) $(CFLAGS) $< -o $@
