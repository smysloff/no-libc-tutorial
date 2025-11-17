#!/usr/bin/env sh

# pure Asm
as --64 -o hello.o hello.s
ld -nostdlib -o hello_s hello.o

# libc C
gcc -o hello_c -O3 hello.c

# no libc C
gcc -ffreestanding -nostdlib -nostartfiles -o hello2_c.o -c hello2.c
ld -nostdlib -o hello2_c hello2_c.o

# simple no-libc C
gcc -ffreestanding -nostdlib -nostartfiles \
    -fno-unwind-tables -fno-asynchronous-unwind-tables \
    -fno-stack-protector -mno-red-zone \
    -Os -s -Wl,--build-id=none \
    -o simple_minimal.o -c simple.c

ld -nostdlib -s --gc-sections --build-id=none \
   -O1 -z noseparate-code -z nosectionheader \
  -o simple_minimal simple_minimal.o

strip --strip-all simple_minimal 2>/dev/null || :
strin -R .comment -R .note.gnu.propertry simple_minimal 2>/dev/null || :
