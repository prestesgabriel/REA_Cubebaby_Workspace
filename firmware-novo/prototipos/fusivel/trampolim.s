.syntax unified
.thumb
.text
.global trampolim
trampolim:
  ldr.w pc, [pc, #0]
  .word 0x00835B01
