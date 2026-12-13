%ifndef PLATFORM_INC
%define PLATFORM_INC

%ifdef PLATFORM_MACOS
    %define SYM(name) _ %+ name
    %define SYS_READ 0x2000003
    %define SYS_WRITE 0x2000004
    %define ERRNO_FUNC ___error

%elifdef PLATFORM_LINUX
    %define SYM(name) name
    %define SYS_READ 0
    %define SYS_WRITE 1
    %define ERRNO_FUNC __errno_location
%else
    %error "Unsupported platform"
%endif

%endif