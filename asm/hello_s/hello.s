.intel_syntax noprefix

# Constants, string literals, etc.
.section .rodata

# msg:      Label referring to first byte of .ascii text
# .ascii    Assembler directive to emit raw ASCII bytes into the current section
# .set      Assembler directive for assembly-time constant. '.' is the location
#           counter for the current byte offset in the section.

msg:
    .ascii "Hello, World!\n"
    .set msg_len, . - msg

# Program text.
.section .text

.global _start

_start:
    # syscall 1 (sys_write) into rax.
    mov rax, 1
    # file descriptor (1 = stdout) into rdi.
    mov rdi, 1
    # Exact address of msg is not known until load time. Compute the address of msg as an
    # offset from current instruction pointer and load into rsi.
    lea rsi, [rip + msg]
    # Message length into rdx.
    mov rdx, msg_len
    # sys_write(fd, buff, length).
    syscall

    # syscall 60 (sys_exit) into rax.
    mov rax, 60
    # Status code (20) into rdi.
    mov rdi, 20
    # sys_exit(code)
    syscall
