.globl _start

.section .text
_start:

  movq    $34, %rax # pause
  syscall

  movq    $60, %rax # exit
  movq    $1, %rdi
  syscall
