
// file: hello2.c

// gcc -ffreestanding -nostdlib -nostartfiles -o hello2_c.o -hello2.c
// ld -nostdlib -o hello2_c hello2_c.o

long sys_write(long fd, const char *buf, unsigned long count);
void sys_exit(long status);

void print_string(const char *str) {
  const char *s;
  for (s = str; *s; ++s);
  sys_write(1, str, s - str);
}

void _start() {
  print_string("Hello, World! <- from C without libc\n");
  sys_exit(0);
}

long sys_write(long fd, const char *buf, unsigned long count) {
  long ret;
  asm volatile(
    "mov %1, %%rax" "\n"
    "mov %2, %%rdi" "\n"
    "mov %3, %%rsi" "\n"
    "mov %4, %%rdx" "\n"
    "syscall" "\n"
    "mov %%rax, %0"
    : "=r" (ret)
    : "i" (1),
      "r" (fd),
      "r" (buf),
      "r" (count)
    : "rax", "rdi", "rsi", "%rdx"
  );
  return ret;
}

__attribute__((noreturn)) void sys_exit(long status) {
  asm volatile(
    "mov $60, %%rax" "\n"
    "mov  %0, %%rdi" "\n"
    "syscall"
    :
    : "r" (status)
    : "rax", "rdi"
  );
  __builtin_unreachable();
}
