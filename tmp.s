.text
.globl main
main:
   li a0, 3
   addi sp, sp, -8
   sd a0, 0(sp)
   li a0, 5
   ld t0, 0(sp)
   addi sp, sp, 8
   sub a0, a0, t0
  ret
