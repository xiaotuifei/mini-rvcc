.text
.globl main
main:
   li a0, 4
   addi sp, sp, -8
   sd a0, 0(sp)
   li a0, 7
   ld t0, 0(sp)
   addi sp, sp, 8
   rem a0, a0, t0
   addi sp, sp, -8
   sd a0, 0(sp)
   li a0, 10
   ld t0, 0(sp)
   addi sp, sp, 8
   add a0, a0, t0
  ret
