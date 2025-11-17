
# file: hello.s
# Код для x86_64

# Ассемблирование в объектный файл
# as --64 -o hello.o hello.s

# Компоновка объектного файла в исполняемый
# Важный ключ `-nostdlib`. Он запрещает использование стандартной библиотеки.
# ld -nostdlib -o hello hello.o


# Объявление секции кода
.section .text

# Точка входа в программу. Настоящая. Вместо main.
.global _start


_start:

  # Системный вызов Linux для записи (sys_write)
  # Номер системного вызова для write: 1 (для x86_64)
  # Полный список: /usr/include/asm/unistd_64.h

  # помещаем аргументы в регистры в соглашении о вызовах Linux x86_64:
  # rax - номер системного вызова
  # rdi - первый аргумент (file descriptor: 1 - stdout)
  # rsi - второй аргумент (указатель на строку)
  # rdx - третий аргумент (длина строки)

  mov $1, %rax           # syscall number: sys_write
  mov $1, %rdi           # fd = 1 (stdout)
  mov $message, %rsi     # указатель на строку
  mov $message_len, %rdx # длина строки
  syscall                # вызов ядра

  # Теперь системный вызов для выхода (sys_exit)
  # Номер системного вызова для exit: 60

  mov $60, %rax # syscall number: sys_exit
  mov  $0, %rdi # status = 0 (код успешного выхода)
  syscall


# Переходим в секцию данных

.section .rodata # "Read-Only Data"
message:
  .ascii "Hello, World! <- from assembler!\n" # Объявляем строку
.set message_len, . - message # Получаем длину строки
