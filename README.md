# Mini-libc

A freestanding, minimalist implementation of the C standard library (`libc`) for Linux (`x86_64`), built directly on top of the kernel syscall interface without any external library dependencies.

## Features Implemented

- **System Call Interface (`syscall.c`, `errno.c`)**: Raw `x86_64` syscall wrapper and proper `errno` propagation on failure.
- **String & Memory Operations (`<string.h>`)**: `strcpy`, `strncpy`, `strcat`, `strncat`, `strlen`, `strcmp`, `strncmp`, `strchr`, `strrchr`, `strstr`, `strrstr`, `memcpy`, `memmove`, `memset`, `memcmp`.
- **Dynamic Memory Management (`<stdlib.h>`, `<sys/mman.h>`)**: Virtual memory mapping (`mmap`, `mremap`, `munmap`) and heap allocation (`malloc`, `calloc`, `realloc`, `realloc_array`, `free`) tracked via an internal doubly-linked memory block list.
- **POSIX File I/O (`<unistd.h>`, `<fcntl.h>`, `<sys/stat.h>`, `<stdio.h>`)**: `open`, `close`, `lseek`, `stat`, `fstat`, `truncate`, `ftruncate`, and `puts`.
- **Process & Time (`<time.h>`, `<unistd.h>`)**: `nanosleep` and `sleep`.

## Building & Testing

```bash
# Build the mini-libc library
cd src && make

# Run the automated test suite
cd ../tests && make check
