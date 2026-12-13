bits 64
%include "platform.inc"

section .text
global SYM(ft_strlen)

SYM(ft_strlen):
    xor rax, rax

.loop:
    cmp byte [rdi + rax], 0
    je .done
    inc rax
    jmp .loop

.done:
    ret