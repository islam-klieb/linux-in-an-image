.section .start, "ax"
.globl _start
_start:
  lla tp, __tls_start
  mv a0, sp
  andi sp, sp, -16
  call startC
