.globl _start

.section .bss
bss_buffer: .skip 10

.section .rodata
data_buffer: .fill 10, 1, 9

.section .text
_start:
  # sbrk
  movq $12, %rax
  movq $0, %rdi
  syscall

  movq %rax, %rdi
  addq $1024, %rdi
  movq $12, %rax
  syscall

  # mmap
  movq $9, %rax
  movq $0, %rdi
  movq $4096, %rsi
  movq $(0x04 | 0x02 | 0x01), %rdx # rwx
  movq $(0x20 | 0x02), %r10 # private & anonymous
  movq $-1, %r8
  movq $0, %r9
  syscall

  # mmap
  movq $9, %rax
  movq $0, %rdi
  movq $4096, %rsi
  movq $(0x02 | 0x01), %rdx # rw
  movq $(0x20 | 0x02), %r10 # private & anonymous
  movq $-1, %r8
  movq $0, %r9
  syscall

  movq    $34, %rax
  syscall

  # exit
  movq    $60, %rax
  movq    $0, %rdi
  syscall
