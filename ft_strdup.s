bits 64
%include "platform.inc"

section .text

global SYM(ft_strdup)
extern SYM(malloc)
extern SYM(ft_strlen)
extern SYM(ft_strcpy)

SYM(ft_strdup):
    push rdi
    call SYM(ft_strlen)
    inc rax
    mov rdi, rax
    call SYM(malloc)

    cmp rax, 0
    je .malloc_fail

    mov rsi, [rsp]
    mov rdi, rax
    call SYM(ft_strcpy)
    add rsp, 8
    ret

.malloc_fail:
    add rsp, 8
    xor rax, rax
    ret 

