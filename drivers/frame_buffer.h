#ifndef FRAME_BUFFER_H
#define FRAME_BUFFER_H

void fb_write_cell(int x, int y, char c, unsigned char colour);
void fb_move_cursor(int x, int y);
void fb_write_string(int x, int y, const char *str, unsigned char colour);
void fb_clear(unsigned char colour);
unsigned char fb_colour(unsigned char foreground, unsigned char background);
void fb_write_number(int x, int y, unsigned int number, unsigned char colour);

#endif
