.global _start

.section .rodata
msg:
    .ascii "Hello, world!\n"    # String with trailing newline
    .equ msglen, . - msg        # Calculate length using current location counter (.)

.section .text
_start:
    # sys_write(stdout, msg, msglen)
    mov $1, %rax                # syscall number 1 (sys_write)
    mov $1, %rdi                # file descriptor 1 (stdout)
    lea msg(%rip), %rsi         # RIP-relative address of msg (position-independent)
    mov $msglen, %rdx           # message byte length
    syscall                     # invoke kernel

    # sys_exit(0)
    mov $60, %rax               # syscall number 60 (sys_exit)
    xor %rdi, %rdi              # exit status 0
    syscall                     # invoke kernel
