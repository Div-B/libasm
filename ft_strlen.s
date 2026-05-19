bits 64

section .text
global _ft_strlen ; ft_strlen for linux

_ft_strlen:
    xor rax, rax

.loop:
    cmp byte [rdi + rax], 0
    je .done
    inc rax
    jmp .loop

.done:
    ret