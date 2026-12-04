# Operating Systems - Worksheet 2

Student: Shailesh Shrestha
Student ID: 25041126
Module: UFCFWK-15-2

## Part 1 - Starting a Tiny OS

### Task 1 - Bootable Kernel

A 32-bit kernel was created using NASM and GRUB.

```asm
mov eax, 0xCAFEBABE
```

Testing confirmed CAFEBABE in the EAX register.

Explanation: [Add your explanation of kernel booting.]

### Task 2 - C Functions

The assembly kernel calls C functions.

```asm
mov esp, kernel_stack_top
call kmain
```

Test results:
- Addition: 60
- Multiplication: 42
- Subtraction: 35

Explanation: [Explain the stack and C function calls.]

### Task 3 - Framebuffer Driver

The framebuffer supports characters, strings,
numbers, cursor movement, colours and screen clearing.

```c
int position = y * FB_WIDTH + x;
```

Testing successfully displayed green text and
the number 60 in white.

Explanation: [Explain framebuffer memory and colours.]

## Build

```bash
make clean
make
```

## Run

```bash
timeout 20s qemu-system-i386 -display curses -boot d -cdrom os.iso -m 32
```

## Part 2 - Inputs and Interrupts

Hardware input support and data type definitions
have been started. Keyboard interrupts, input
buffering and terminal commands remain incomplete.

## Reflection

[Describe your learning and challenges.]

## References and AI Assistance

- UWE Operating Systems Worksheet 2
- The Little Book About OS Development
- ChatGPT: code examples, implementation assistance,
  debugging, terminal commands and documentation.
