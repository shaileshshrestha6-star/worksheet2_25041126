#include "interrupts.h"
#include "../source/io.h"
#include "frame_buffer.h"
#include "pic.h"

#define INTERRUPTS_KEYBOARD 33

struct IDTDescriptor idt_descriptors[256];
struct IDT idt;

void interrupts_init_descriptor(s32int index, u32int address)
{
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;
    idt_descriptors[index].offset_low = address & 0xFFFF;
    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved = 0;
    idt_descriptors[index].type_and_attr = 0x8E;
}

void interrupts_install_idt(void)
{
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD,
                              (u32int)interrupt_handler_33);

    idt.address = (u32int)idt_descriptors;
    idt.size = sizeof(idt_descriptors) - 1;

    load_idt((u32int)&idt);
    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);
}

void interrupt_handler(struct cpu_state cpu, u32int interrupt)
{
    (void)cpu;

    if (interrupt == INTERRUPTS_KEYBOARD) {
        unsigned char scan = inb(0x60);

        fb_write_string(0, 5, "Scan code:     ", 15);
        fb_write_number(11, 5, scan, 15);

        pic_acknowledge(interrupt);
    }
}
