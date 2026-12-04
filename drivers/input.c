#include "input.h"

static char buffer[INPUT_BUFFER_SIZE];
static volatile unsigned int head = 0;
static volatile unsigned int tail = 0;

void input_push(char c)
{
    unsigned int next = (head + 1) % INPUT_BUFFER_SIZE;

    if (next != tail) {
        buffer[head] = c;
        head = next;
    }
}

int getc(void)
{
    if (head == tail)
        return -1;

    char c = buffer[tail];
    tail = (tail + 1) % INPUT_BUFFER_SIZE;

    return (unsigned char)c;
}

int readline(char *output, int size)
{
    int length = 0;

    if (size <= 0)
        return -1;

    while (1) {
        int c = getc();

        if (c == -1)
            continue;

        if (c == '\n')
            break;

        if (c == 8) {
            if (length > 0)
                length--;
        } else if (c >= 32 && length < size - 1) {
            output[length++] = (char)c;
        }
    }

    output[length] = '\0';
    return length;
}
