#ifndef INCLUDE_INPUT_H
#define INCLUDE_INPUT_H

#define INPUT_BUFFER_SIZE 256

void input_push(char c);
int getc(void);
int readline(char *buffer, int size);

#endif
