bits 64
%include "platform.inc"

section .text
global SYM(ft_strcpy)

SYM(ft_strcpy):
    mov rax, rdi 
    push rbx
    xor rbx,rbx
.loop:
    mov cl, byte [rsi + rbx]
    mov byte [rdi + rbx],cl
    cmp cl, 0
    je .done
    inc rbx
    jmp .loop
.done:
    pop rbx
    ret