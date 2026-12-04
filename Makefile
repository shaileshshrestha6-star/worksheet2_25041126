all: os.iso

source/loader.o: source/loader.asm
	nasm -f elf source/loader.asm -o source/loader.o

kernel.elf: source/loader.o source/link.ld
	ld -T source/link.ld -melf_i386 source/loader.o -o kernel.elf

os.iso: kernel.elf iso/boot/grub/menu.lst iso/boot/grub/stage2_eltorito
	cp kernel.elf iso/boot/
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32

clean:
	rm -f source/*.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run clean
