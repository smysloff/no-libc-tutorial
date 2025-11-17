
// file: simple.c

#include "syscalls.h"

void print_string(const char *str) {
  const char *s;
  for (s = str; *s; ++s);
  sys_write(1, str, s - str);
}

void _start() {
  print_string("Hello, World! <- simple no libc C\n");
  sys_exit(0);
}
