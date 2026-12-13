bits 64

section .text

global _ft_strdup
extern _malloc
extern _ft_strlen
extern _ft_strcpy

_ft_strdup:
    push rdi
    call _ft_strlen
    inc rax
    mov rdi, rax
    call _malloc

    cmp rax, 0
    je .malloc_fail

    mov rsi, [rsp]
    mov rdi, rax
    call _ft_strcpy
    add rsp, 8
    ret

.malloc_fail:
    add rsp, 8
    xor rax, rax
    ret 

