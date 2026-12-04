#include "../drivers/terminal.h"
#include "../drivers/input.h"
#include "../drivers/interrupts.h"
#include "io.h"
#include "../drivers/pic.h"
#include "../drivers/frame_buffer.h"

volatile int sum_result;
volatile int multiply_result;
volatile int subtract_result;

int sum_of_three(int a, int b, int c)
{
    return a + b + c;
}

int multiply(int a, int b)
{
    return a * b;
}

int subtract(int a, int b)
{
    return a - b;
}

void kmain(void)
{
    sum_result = sum_of_three(10, 20, 30);
    multiply_result = multiply(6, 7);
    subtract_result = subtract(50, 15);
    fb_clear(fb_colour(15, 0));
    fb_write_string(0, 0, "Framebuffer test", fb_colour(10, 0));
    fb_write_number(0, 2, sum_result, fb_colour(15, 0));
    fb_move_cursor(0, 3);
    interrupts_install_idt();
    outb(PIC_1_DATA, 0xFD);
    __asm__ volatile("sti");
    terminal_run();
}

