
// file: syscalls.h

#pragma once

#define SYS_WRITE 1
#define SYS_EXIT 60

static inline long syscall1(long n, long a1) {
  long ret;
  asm volatile(
    "mov %1, %%rax" "\n"
    "mov %2, %%rdi" "\n"
    "syscall"       "\n"
    "mov %%rax, %0"
    : "=r" (ret)
    : "r" (n), "r" (a1)
    : "rax", "rdi"
  );
  return ret;
}

static inline long syscall3(long n, long a1, long a2, long a3) {
  long ret;
  asm volatile(
    "mov %1, %%rax" "\n"
    "mov %2, %%rdi" "\n"
    "mov %3, %%rsi" "\n"
    "mov %4, %%rdx" "\n"
    "syscall"       "\n"
    "mov %%rax, %0"
    : "=r" (ret)
    : "r" (n), "r" (a1), "r" (a2), "r" (a3)
    : "rax", "rdi", "rsi", "rdx"
  );
  return ret;
}

static inline long sys_write(long fd, const char *buf, unsigned long count) {
  return syscall3(SYS_WRITE, fd, (long)buf, count);
}

_Noreturn static inline void sys_exit(long status) {
  syscall1(SYS_EXIT, status);
  __builtin_unreachable();
}
