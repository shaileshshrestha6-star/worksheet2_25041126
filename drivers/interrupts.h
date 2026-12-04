#ifndef INCLUDE_INTERRUPTS
#define INCLUDE_INTERRUPTS

#include "types.h"

struct IDT {
    u16int size;
    u32int address;
} __attribute__((packed));

struct IDTDescriptor {
    u16int offset_low;
    u16int segment_selector;
    u8int reserved;
    u8int type_and_attr;
    u16int offset_high;
} __attribute__((packed));

void interrupts_install_idt(void);
void load_idt(u32int idt_address);
void interrupt_handler_33(void);

struct cpu_state {
    u32int edi, esi, ebp, edx, ecx, ebx, eax;
} __attribute__((packed));


#endif
