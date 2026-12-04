#include "interrupts.h"
#include "input.h"
#include "keyboard.h"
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
        unsigned char scan = keyboard_read_scan_code();
        unsigned char ascii = keyboard_scan_code_to_ascii(scan);
        if (ascii != 0)
            input_push(ascii);

        static int x = 0;
        static int y = 5;
        if (ascii == 8) {
            if (x > 0) {
                x--;
                fb_write_cell(x, y, 32, 15);
                fb_move_cursor(x, y);
            }
        } else if (ascii == 10) {
            x = 0;
            y++;
            fb_move_cursor(x, y);
        } else if (ascii >= 32 && x < 80) {
            fb_write_cell(x++, y, ascii, 15);
            fb_move_cursor(x, y);
        }

        if (x >= 80) {
            x = 0;
            y++;
        }
        if (y >= 25) {
            fb_clear(15);
            x = 0;
            y = 0;
        }
        fb_move_cursor(x, y);
        pic_acknowledge(interrupt);
    }
}
