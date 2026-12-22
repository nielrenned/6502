  .macro mov16, source, dest
    lda \source
    sta \dest
    lda \source+1
    sta \dest+1
  .endm

  .macro loadaddr, addr, dest
    lda #<\addr
    sta \dest
    lda #>\addr
    sta \dest + 1
  .endm

  .macro inc16, reg
    clc
    lda \reg
    adc #1      ; add 1 (2s complement conversion)
    sta \reg
    bcc .doneinc\@
    lda \reg + 1
    adc #0      ; Carry flag is already set, so we can just add 0 to save one instruction
    sta \reg + 1
.doneinc\@:
  .endm

  .macro dec16, reg
    sec
    lda \reg
    sbc #1
    sta \reg
    bcs .donedec\@
    sec
    lda \reg + 1
    sbc #1
    sta \reg + 1
.donedec\@:
  .endm

; R16 = A16 + B16
add16:
  clc
  lda A16
  adc B16
  sta R16
  lda A16 + 1
  adc B16 + 1
  sta R16 + 1
  rts


; R16 = A16 - B16
sub16:
  sec
  lda A16
  sbc B16
  sta R16

  lda A16 + 1
  bcs .no_borrow ; If carry is still set, we did not need to borrow from the high byte
  sec
  sbc #1
.no_borrow:
  sec
  sbc B16 + 1
  sta R16 + 1
  rts

; Divides A16 by B16
; Q16 = quotient
; R16 = remainder
divmod16:
  ; Init remainder to be zero
  lda #0
  sta R16
  sta R16+1

  ; Init quotient with A16
  mov16 A16, Q16
  clc

  ldx #16
.divloop:
  ; rotate quotient and remainder
  rol Q16
  rol Q16 + 1
  rol R16
  rol R16 + 1

  ; a,y = dividend - divisor
  sec
  lda R16
  sbc B16
  tay ; save low byte of subtraction in Y register
  lda R16 + 1
  sbc B16 + 1
  bcc .ignore_result  ; branch if dividend < divisor
  sty R16
  sta R16 + 1

.ignore_result:
  dex
  bne .divloop
  
  rol Q16 ; Shift in last bit of the quotient
  rol Q16 + 1
  rts


; R32 = A32 + B32
add32:
  clc
  lda A32
  adc B32
  sta R32

  lda A32 + 1
  adc B32 + 1
  sta R32 + 1

  lda A32 + 2
  adc B32 + 2
  sta R32 + 2

  lda A32 + 3
  adc B32 + 3
  sta R32 + 3
  rts


; R32 = A16 * B16
mul16:
  lda #0
  sta R32 + 2
  sta R32 + 3
  ldx #16
.shift_r:
  lsr B16 + 1
  ror B16
  bcc .rotate_r
  lda R32 + 2
  clc
  adc A16
  sta R32 + 2
  lda R32 + 3
  adc A16 + 1
  sta R32 + 3
.rotate_r:
  ror A
  sta R32 + 3
  ror R32 + 2
  ror R32 + 1
  ror R32
  dex
  bne .shift_r
  rts