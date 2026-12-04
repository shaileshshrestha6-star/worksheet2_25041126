#include "keyboard.h"
#include "../source/io.h"

#define KEYBOARD_DATA_PORT 0x60

u8int keyboard_read_scan_code(void)
{
    return inb(KEYBOARD_DATA_PORT);
}

u8int keyboard_scan_code_to_ascii(u8int scan_code)
{
    if (scan_code & 0x80)
        return 0;

    switch (scan_code) {
        case 0x1E: return 'a';
        case 0x30: return 'b';
        case 0x2E: return 'c';
        case 0x39: return ' ';
        case 0x0E: return '\b';
        case 0x1C: return '\n';
        default: return 0;
    }
}
