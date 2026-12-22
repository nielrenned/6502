; BIOS

  .include "zp.s"

PORTB = $6000
PORTA = $6001
DDR_B = $6002
DDR_A = $6003

E  = %10000000
RW = %01000000
RS = %00100000

  .macro print_string, str_addr
    lda #<\str_addr
    sta MSG_ADDR
    lda #>\str_addr
    sta MSG_ADDR+1
    jsr lcd_print_string
  .endm

lcd_init:
  lda #%11111111 ; Set all bits of Port B to output
  sta DDR_B

  lda #%11100000 ; Set top 3 bits of Port A to output
  sta DDR_A

  lda #%00111000 ; Set 8-bit mode; 2-line display; 5x8 font
  jsr lcd_instruction
  lda #%00001110 ; Display on; cursor on; blink off
  jsr lcd_instruction
  lda #%00000110 ; Increment and shift cursor; don't shift display
  jsr lcd_instruction
  lda #%00000001 ; Clear display
  jsr lcd_instruction

  rts


; Loops until the LCD is ready to receive a command
lcd_wait:
  pha
  lda #%00000000
  sta DDR_B       ; Set Port B to input

.busy_loop:
  lda #RW
  sta PORTA      
  lda #(RW | E)
  sta PORTA
  lda PORTB
  and #%10000000
  bne .busy_loop ; Loop while busy flag is set (bne will jump if the result of the `and` is non-zero)

  lda #RW
  sta PORTA
  lda #%11111111  ; Set Port B to output
  sta DDR_B
  pla
  rts


; Sends register A to the LCD
; Clobbers A
lcd_instruction:
  jsr lcd_wait
  sta PORTB
  lda #0         ; Clear RS/RW/E bits
  sta PORTA      
  lda #E         ; Set enable bit to send the instruction
  sta PORTA
  lda #0         ; Clear RS/RW/E bits
  sta PORTA
  rts


; Prints the character in A to the LCD
; Clobbers A
lcd_print_char:
  jsr lcd_wait
  sta PORTB
  lda #RS
  sta PORTA
  lda #(RS | E)
  sta PORTA
  lda #RS
  sta PORTA
  rts


; Prints the (null-terminated) string pointed to by MSG_ADDR to the LCD
lcd_print_string:
  ldy #0
.print_loop:
  lda (MSG_ADDR),y
  cmp #0
  beq .done
  cmp #10        ; \n is ascii value 10
  beq .newline
  jsr lcd_print_char
  bra .next_char
.newline:
  lda #%11000000 ; Move cursor to start of second line
  jsr lcd_instruction
.next_char:
  iny
  jmp .print_loop
.done:
  rts


; Print the contents of A16 at the cursor, interpreted as an unsigned integer
; Clobbers A16 and B16
; lcd_print_u16:
;   lda #10
;   sta B16
;   lda #0
;   sta B16 + 1
;   sta DEC_DIGITS ; Reset digit string
; .digit_loop:
;   jsr divmod16

;   lda R16
;   clc
;   adc #"0"
;   jsr push_char

;   mov16 Q16, A16 ; put quotient back in A

;   lda A16
;   ora A16 + 1
;   bne .digit_loop ; branch if the quotient is not zero 
  
;   print_string DEC_DIGITS
;   rts

; ; Print the contents of A16 at the cursor, interpreted as a signed integer
; ; Clobbers A16 and B16
; lcd_print_s16:
;   ; Check if sign bit is set
;   lda A16 + 1
;   bpl .positive

;   ; If negative, negate A, print a hyphen, and then print the positive version
;   eor #$ff
;   sta A16 + 1 ; invert high byte of A16

;   lda A16
;   eor #$ff    ; invert low byte of A16
;   inc16 A16   ; add 1 to A16 (2s complement)

;   lda #"-"
;   jsr lcd_print_char

; .positive
;   jsr lcd_print_u16
;   rts


; Add the character in the A register to the beginning of the null-terminated string
; poined to by DEC_16_DIGITS
push_char:
  pha
  ldy #0
.char_loop:
  lda DEC_DIGITS,y
  tax
  pla
  sta DEC_DIGITS,y
  iny
  txa
  pha
  bne .char_loop

  pla
  sta DEC_DIGITS,y
  rts
