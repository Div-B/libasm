bits 64

section .text

global _ft_read
;extern __errno_location linux
extern ___error

_ft_read:
    mov rax, 0x2000003; xor rax, rax
    syscall
    jc .error
                ;cmp rax, 0
                ;jl .error
    ret
.error:
    push rax
    call ___error
    pop rdi
    mov [rax], edi
    mov rax, -1
    ret
.errorlinux:
    neg rax
    mov rdi, rax
    ;call __errno_location
    mov [rax], edi
    mov rax, -1
    ret