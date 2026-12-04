#include "frame_buffer.h"
#include "../source/io.h"

#define FB_WIDTH 80
#define FB_HEIGHT 25

static volatile unsigned short *fb =
    (volatile unsigned short *)0xB8000;

void fb_write_cell(int x, int y, char c, unsigned char colour)
{
    if (x < 0 || x >= FB_WIDTH || y < 0 || y >= FB_HEIGHT)
        return;
    int position = y * FB_WIDTH + x;
    unsigned short value = ((unsigned short)colour << 8) | (unsigned char)c;

    fb[position] = value;
}

#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT 0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND 15

void fb_move_cursor(int x, int y)
{
    if (x < 0 || x >= FB_WIDTH || y < 0 || y >= FB_HEIGHT)
        return;
    unsigned short position = y * FB_WIDTH + x;

    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (position >> 8) & 0xFF);

    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, position & 0xFF);
}

void fb_write_string(int x, int y, const char *str, unsigned char colour)
{
    while (*str != '\0' && x < FB_WIDTH)
    {
        fb_write_cell(x, y, *str, colour);
        x++;
        str++;
    }
}

void fb_clear(unsigned char colour)
{
    for (int y = 0; y < FB_HEIGHT; y++)
    {
        for (int x = 0; x < FB_WIDTH; x++)
        {
            fb_write_cell(x, y, ' ', colour);
        }
    }

    fb_move_cursor(0, 0);
}

unsigned char fb_colour(unsigned char foreground, unsigned char background)
{
    return ((background & 0x0F) << 4) | (foreground & 0x0F);
}

void fb_write_number(int x, int y, unsigned int number, unsigned char colour)
{
    char digits[11];
    int i = 0;

    do
    {
        digits[i++] = '0' + number % 10;
        number /= 10;
    } while (number != 0);

    while (i > 0)
    {
        fb_write_cell(x++, y, digits[--i], colour);
    }
}
