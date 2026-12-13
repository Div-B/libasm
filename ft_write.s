bits 64
%include "platform.inc"

section .text

global SYM(ft_write)

extern ERRNO_FUNC

SYM(ft_write):
    mov rax, SYS_WRITE
    syscall
%ifdef PLATFORM_MACOS
    jc .error
%else
    cmp rax, 0
    jl .error
%endif
    ret

.error:

%ifdef PLATFORM_LINUX
    neg rax
%endif

    push rax
    call ERRNO_FUNC
    pop rdi
    mov [rax], edi
    mov rax, -1
    ret
