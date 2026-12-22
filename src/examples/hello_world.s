  .org $8000
  .include "../lib/zp.s"
  .include "../lib/bios.s"

reset:
  jsr lcd_init

  print_string msg

  stp

msg:
  .asciiz "Hello, world!"

  .org $fffc
  .word reset
  .word $0000