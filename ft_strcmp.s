bits 64
%include "platform.inc"
section .text

global SYM(ft_strcmp)
SYM(ft_strcmp):
    xor rcx, rcx

.loop:
    mov al, byte[rdi +rcx]
    mov dl, byte[rsi + rcx]
    cmp dl,al
    jne .diff

    cmp al, 0
    je .equal

    inc rcx
    jmp .loop
.diff:
    movzx rax, al
    movzx rdx,dl
    sub rax, rdx
    ret
.equal:
    xor rax, rax
    ret
.done:
    ret