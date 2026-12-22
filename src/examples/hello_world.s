  .org $8000
  .include "bios.s"

reset:
  jsr lcd_init
  print_string msg
  stp

msg:
  .asciiz "Hello, world!"

  .org $fffc
  .word reset
  .word $0000