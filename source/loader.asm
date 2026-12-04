
global loader

extern kmain
extern sum_result
extern multiply_result
extern subtract_result

MAGIC_NUMBER equ 0x1BADB002
FLAGS equ 0x0
CHECKSUM equ -MAGIC_NUMBER

section .bss
align 4

kernel_stack:
    resb 4096
kernel_stack_top:

section .text
align 4

dd MAGIC_NUMBER
dd FLAGS
dd CHECKSUM

loader:
    mov esp, kernel_stack_top

    call kmain

    mov eax, [sum_result]
    mov ebx, [multiply_result]
    mov ecx, [subtract_result]

.loop:
    jmp .loop

