# libasm

# Libasm — x86-64 Assembly Library

## Overview

Libasm is a low-level programming project that reimplements standard C library functions in x86-64 assembly using NASM.

The implementations are packaged into a static library (`libasm.a`) that can be linked with C applications. This repo also includes an automated test suite covering functional correctness, edge cases, memory ownership and system call behaviour.

## Technical Highlights

- **x86-64 Assembly:** Manual register management, pointer arithmetic, memory addressing and control flow.
- **Application Binary Interface (ABI):** Function argument passing, return values, register preservation and 16-byte stack alignment.
- **Direct System Calls:** Implementation of read and write operations through kernel system calls.
- **Error Handling:** Translation of kernel error responses into standard C return values and `errno`.
- **Conditional Assembly:** Shared NASM macros for platform-specific symbol naming, syscall numbers and error handling.
- **Automated Testing:** Assertion-based tests covering all six implemented functions.
- **Build Automation:** Makefile-based compilation, dependency management and test execution.

## Implemented Functions

| Function | Standard Equivalent | Description |
|---|---|---|
| `ft_strlen` | `strlen` | Calculates the length of a null-terminated string. |
| `ft_strcpy` | `strcpy` | Copies a string, including its null terminator, into a destination buffer. |
| `ft_strcmp` | `strcmp` | Compares two strings lexicographically using unsigned byte values. |
| `ft_strdup` | `strdup` | Allocates memory and creates an independent copy of a string. |
| `ft_read` | `read` | Reads bytes from a file descriptor using a direct system call. |
| `ft_write` | `write` | Writes bytes to a file descriptor using a direct system call. |

## Platform Compatibility

Platform-specific differences are managed through conditional assembly and a shared configuration file, `platform.inc`.

| Property | macOS (x86-64) | Linux (x86-64) |
|---|---|---|
| Object format | Mach-O | ELF |
| NASM format | `macho64` | `elf64` |
| C symbol naming | Underscore prefix | No additional prefix |
| Read syscall | `0x2000003` | `0` |
| Write syscall | `0x2000004` | `1` |
| Syscall error detection | Carry flag | Negative return value |
| Error accessor | `___error` | `__errno_location` |
| Runtime verification | Tested | Pending |

The Makefile automatically detects the operating system and selects the corresponding compilation flags.

The library targets the x86-64 instruction set. Native ARM64 assembly is not implemented.

## Project Structure

```
libasm/
├── Makefile
├── README.md
├── libasm.h
├── platform.inc
├── ft_strlen.s
├── ft_strcpy.s
├── ft_strcmp.s
├── ft_strdup.s
├── ft_read.s
├── ft_write.s
├── main.c
└── tests/
    ├── test_main.c
    ├── test_strlen.c
    ├── test_strcpy.c
    ├── test_strcmp.c
    ├── test_strdup.c
    ├── test_read.c
    └── test_write.c
```

- `libasm.h` — Public C interface for the assembly functions.
- `platform.inc` — Shared platform-specific assembly definitions.
- `main.c` — Manual basic tests and comparison against standard libc functions.
- `tests/` — Automated function-specific test modules.
- `Makefile` — Library compilation, dependency management and test execution.

## Getting Started

### Prerequisites

- An x86-64-compatible development environment
- NASM
- C compiler (GCC or Clang)
- Make
- `ar` archive utility

### Clone the Repository

```bash
git clone https://github.com/Div-B/libasm.git
cd libasm
```

### Build the Library

```bash
make
```

This generates the static library:

```
libasm.a
```

### Build Commands

| Command | Description |
|---|---|
| `make` | Build the static library. |
| `make test` | Build the manual test executable. |
| `make check` | Build and run the automated test suite. |
| `make clean` | Remove object files. |
| `make fclean` | Remove generated library and test executables. |
| `make re` | Rebuild the library from scratch. |


## Implementation Details

### Calling Conventions

The assembly functions follow the x86-64 System V calling convention used by the target environments.

Key considerations include:

- Passing function arguments through registers.
- Returning results through `rax`.
- Preserving callee-saved registers when required.
- Maintaining stack alignment before calling external functions.
- Restoring the stack correctly before returning to the caller.

### Platform Abstraction

Platform-specific differences are centralized in `platform.inc`.

A parameterized macro provides consistent symbol declarations and references across Mach-O and ELF targets.

```nasm
%ifdef PLATFORM_MACOS
    %define SYM(name) _ %+ name
%elifdef PLATFORM_LINUX
    %define SYM(name) name
%endif
```

This allows the same assembly source to be used for both target platforms while minimizing duplicated implementation logic.

## Testing

The project includes manual smoke tests and automated assertion-based tests.

### Manual Testing

```bash
make test
./test
```

The manual test program compares selected assembly function results against standard libc behaviour.

### Automated Testing

```bash
make check
```

The automated test suite is organized into independent modules for each implemented function.

### Test Coverage

| Function | Coverage |
|---|---|
| `ft_strlen` | Empty strings, embedded null characters, special characters, extended byte values and long strings. |
| `ft_strcpy` | Return pointer, null termination, destination boundaries, exact-capacity buffers and byte preservation. |
| `ft_strcmp` | Equal strings, different lengths, prefixes, case sensitivity, unsigned byte comparison and long strings. |
| `ft_strdup` | Allocation, independent memory ownership, repeated allocations, empty strings and long strings. |
| `ft_read` | Partial reads, end-of-file, binary data, zero-byte reads, invalid descriptors and nonblocking reads. |
| `ft_write` | Binary data, zero-byte writes, requested byte counts, invalid descriptors, sequential writes and broken pipes. |

### Memory Diagnostics

On macOS, the test executable can be inspected for memory leaks using:

```bash
make check
leaks --atExit -- ./test_suite
```

## Known Limitations

- Full Linux linking and runtime regression testing remain pending.
- The tests focus on valid function contracts and defined error conditions rather than undefined behaviour.
- Bonus functions are in progress.


## Project Context

Developed as part of the 42 curriculum.