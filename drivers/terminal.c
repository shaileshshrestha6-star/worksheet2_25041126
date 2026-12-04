#include "terminal.h"
#include "input.h"
#include "frame_buffer.h"




static int equal(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

void terminal_run(void)
{
    char command[128];

    while (1) {
        readline(command, sizeof(command));

        if (equal(command, "help")) {
            fb_write_string(0, 20, "Commands: help, clear, version", 15);
        } else if (equal(command, "clear")) {
            fb_clear(15);
            fb_move_cursor(0, 0);
        } else if (equal(command, "version")) {
            fb_write_string(0, 20, "OS Version 1.0", 15);
        } else {
            fb_write_string(0, 20, "Unknown command", 15);
        }
    }
}
