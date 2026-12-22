typedef uint8_t AddressMode;

typedef struct {
  char        mnemonic[5];
  AddressMode addressMode;
} OpCode;

typedef struct {
  char    form[16];
  uint8_t operandSize;
} AddressModeInfo;

// 65C02 opcode table for decoding instructions while monitoring the bus
const AddressMode AM_ABS      = 0;     // Absolute                             a
const AddressMode AM_ABS_X_ID = 1;     // Absolute Indexed Indirect            (a,x)
const AddressMode AM_ABS_X    = 2;     // Absolute Indexed with X              a,x
const AddressMode AM_ABS_Y    = 3;     // Absolute Indexed with Y              a,y
const AddressMode AM_ABS_IDR  = 4;     // Absolute Indirect                    (a)
const AddressMode AM_ACC      = 5;     // Accumulator                          A
const AddressMode AM_IMM      = 6;     // Immediate Addressing                 #
const AddressMode AM_IMP      = 7;     // Implied or Stack                     i  
const AddressMode AM_REL      = 8;     // Program Counter Relative             r
const AddressMode AM_ZP       = 9;     // Zero Page                            zp
const AddressMode AM_ZP_X_IDR = 10;    // Zero Page Indexed Indirect           (zp,x)
const AddressMode AM_ZP_X     = 11;    // Zero Page Indexed with X             zp,x
const AddressMode AM_ZP_Y     = 12;    // Zero Page Indexed with Y             zp,y
const AddressMode AM_ZP_IDR   = 13;    // Zero Page Indirect                   (zp)  
const AddressMode AM_ZP_IDR_Y = 14;    // Zero Page Indirect Indexed with Y    (zp),y

const OpCode OP_CODES[] = {
  { "BRK", AM_IMP }, { "ORA", AM_ZP_X_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "TSB", AM_ZP },      { "ORA", AM_ZP },    { "ASL", AM_ZP },    { "RMB0", AM_ZP },    // $00 - $07 
  { "PHP", AM_IMP }, { "ORA", AM_IMM },       { "ASL", AM_ACC },     { "???", AM_IMP },     { "TSB", AM_ABS },     { "ORA", AM_ABS },   { "ASL", AM_ABS },   { "BBR0", AM_REL },   // $08 - $0F
  { "BPL", AM_REL }, { "ORA", AM_ZP_IDR_Y },  { "ORA", AM_ZP_IDR },  { "???", AM_IMP },     { "TRB", AM_ZP },      { "ORA", AM_ZP_X },  { "ASL", AM_ZP_X },  { "RMB1", AM_ZP },    // $10 - $17 
  { "CLC", AM_IMP }, { "ORA", AM_ABS_Y },     { "INC", AM_ACC },     { "???", AM_IMP },     { "TRB", AM_ABS },     { "ORA", AM_ABS_X }, { "ASL", AM_ABS_X }, { "BBR1", AM_REL },   // $18 - $1F
  { "JSR", AM_ABS }, { "AND", AM_ZP_X_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "BIT", AM_ZP },      { "AND", AM_ZP },    { "ROL", AM_ZP },    { "RMB2", AM_ZP },    // $20 - $27 
  { "PLP", AM_IMP }, { "AND", AM_IMM },       { "ROL", AM_ACC },     { "???", AM_IMP },     { "BIT", AM_ABS },     { "AND", AM_ABS },   { "ROL", AM_ABS },   { "BBR2", AM_REL },   // $28 - $2F
  { "BMI", AM_REL }, { "AND", AM_ZP_IDR_Y },  { "AND", AM_ZP_IDR },  { "???", AM_IMP },     { "BIT", AM_ZP_X },    { "AND", AM_ZP_X },  { "ROL", AM_ZP_X },  { "RMB3", AM_ZP },    // $30 - $37 
  { "SEC", AM_IMP }, { "AND", AM_ABS_Y },     { "DEC", AM_ACC },     { "???", AM_IMP },     { "BIT", AM_ABS_X },   { "AND", AM_ABS_X }, { "ROL", AM_ABS_X }, { "BBR3", AM_REL },   // $38 - $3F
  { "RTI", AM_IMP }, { "EOR", AM_ZP_X_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "???", AM_IMP },     { "EOR", AM_ZP },    { "LSR", AM_ZP },    { "RMB4", AM_ZP },    // $40 - $47 
  { "PHA", AM_IMP }, { "EOR", AM_IMM },       { "LSR", AM_ACC },     { "???", AM_IMP },     { "JMP", AM_ABS },     { "EOR", AM_ABS },   { "LSR", AM_ABS },   { "BBR4", AM_REL },   // $48 - $4F
  { "BVC", AM_REL }, { "EOR", AM_ZP_IDR_Y },  { "EOR", AM_ZP_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "EOR", AM_ZP_X },  { "LSR", AM_ZP_X },  { "RMB5", AM_ZP },    // $50 - $57 
  { "CLI", AM_IMP }, { "EOR", AM_ABS_Y },     { "PHY", AM_IMP },     { "???", AM_IMP },     { "???", AM_IMP },     { "EOR", AM_ABS_X }, { "LSR", AM_ABS_X }, { "BBR5", AM_REL },   // $58 - $5F
  { "RTS", AM_IMP }, { "ADC", AM_ZP_X_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "STZ", AM_ZP },      { "ADC", AM_ZP },    { "ROR", AM_ZP },    { "RMB6", AM_ZP },    // $60 - $67 
  { "PLA", AM_IMP }, { "ADC", AM_IMM },       { "ROR", AM_ACC },     { "???", AM_IMP },     { "JMP", AM_ABS_IDR }, { "ADC", AM_ABS },   { "ROR", AM_ABS },   { "BBR6", AM_REL },   // $68 - $6F
  { "BVS", AM_REL }, { "ADC", AM_ZP_IDR_Y },  { "ADC", AM_ZP_IDR },  { "???", AM_IMP },     { "STZ", AM_ZP_X },    { "ADC", AM_ZP_X },  { "ROR", AM_ZP_X },  { "RMB7", AM_ZP },    // $70 - $77 
  { "SEI", AM_IMP }, { "ADC", AM_ABS_Y },     { "PLY", AM_IMP },     { "???", AM_IMP },     { "JMP", AM_ABS_X_ID },{ "ADC", AM_ABS_X }, { "ROR", AM_ABS_X }, { "BBR7", AM_REL },   // $78 - $7F
  { "BRA", AM_REL }, { "STA", AM_ZP_X_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "STY", AM_ZP },      { "STA", AM_ZP },    { "STX", AM_ZP },    { "SMB0", AM_ZP },    // $80 - $87 
  { "DEY", AM_IMP }, { "BIT", AM_IMM },       { "TXA", AM_IMP },     { "???", AM_IMP },     { "STY", AM_ABS },     { "STA", AM_ABS },   { "STX", AM_ABS },   { "BBS0", AM_REL },   // $88 - $8F
  { "BCC", AM_REL }, { "STA", AM_ZP_IDR_Y },  { "STA", AM_ZP_IDR },  { "???", AM_IMP },     { "STY", AM_ZP_X },    { "STA", AM_ZP_X },  { "STX", AM_ZP_Y },  { "SMB1", AM_ZP },    // $90 - $97 
  { "TYA", AM_IMP }, { "STA", AM_ABS_Y },     { "TXS", AM_IMP },     { "???", AM_IMP },     { "STZ", AM_ABS },     { "STA", AM_ABS_X }, { "STZ", AM_ABS_X }, { "BBS1", AM_REL },   // $98 - $9F
  { "LDY", AM_IMM }, { "LDA", AM_ZP_X_IDR },  { "LDX", AM_IMM },     { "???", AM_IMP },     { "LDY", AM_ZP },      { "LDA", AM_ZP },    { "LDX", AM_ZP },    { "SMB2", AM_ZP },    // $A0 - $A7 
  { "TAY", AM_IMP }, { "LDA", AM_IMM },       { "TAX", AM_IMP },     { "???", AM_IMP },     { "LDY", AM_ABS },     { "LDA", AM_ABS },   { "LDX", AM_ABS },   { "BBS2", AM_REL },   // $A8 - $AF
  { "BCS", AM_REL }, { "LDA", AM_ZP_IDR_Y },  { "LDA", AM_ZP_IDR },  { "???", AM_IMP },     { "LDY", AM_ZP_Y },    { "LDA", AM_ZP_X },  { "LDX", AM_ZP_Y },  { "SMB3", AM_ZP },    // $B0 - $B7 
  { "CLV", AM_IMP }, { "LDA", AM_ABS_Y },     { "TSX", AM_IMP },     { "???", AM_IMP },     { "LDY", AM_ABS_Y },   { "LDA", AM_ABS_X }, { "LDX", AM_ABS_Y }, { "BBS3", AM_REL },   // $B8 - $BF
  { "CPY", AM_IMM }, { "CMP", AM_ZP_X_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "CPY", AM_ZP },      { "CMP", AM_ZP },    { "DEC", AM_ZP },    { "SMB4", AM_ZP },    // $C0 - $C7 
  { "INY", AM_IMP }, { "CMP", AM_IMM },       { "DEX", AM_IMP },     { "WAI", AM_IMP },     { "CPY", AM_ABS },     { "CMP", AM_ABS },   { "DEC", AM_ABS },   { "BBS4", AM_REL },   // $C8 - $CF
  { "BNE", AM_REL }, { "CMP", AM_ZP_IDR_Y },  { "CMP", AM_ZP_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "CMP", AM_ZP_X },  { "DEC", AM_ZP_X },  { "SMB5", AM_ZP },    // $D0 - $D7 
  { "CLD", AM_IMP }, { "CMP", AM_ABS_Y },     { "PHX", AM_IMP },     { "STP", AM_IMP },     { "???", AM_IMP },     { "CMP", AM_ABS_X }, { "DEC", AM_ABS_X }, { "BBS5", AM_REL },   // $D8 - $DF
  { "CPX", AM_IMM }, { "SBC", AM_ZP_X_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "CPX", AM_ZP },      { "SBC", AM_ZP },    { "INC", AM_ZP },    { "SMB6", AM_ZP },    // $E0 - $E7 
  { "INX", AM_IMP }, { "SBC", AM_IMM },       { "NOP", AM_IMP },     { "???", AM_IMP },     { "CPX", AM_ABS },     { "SBC", AM_ABS },   { "INC", AM_ABS },   { "BBS6", AM_REL },   // $E8 - $EF
  { "BEQ", AM_REL }, { "SBC", AM_ZP_IDR_Y },  { "SBC", AM_ZP_IDR },  { "???", AM_IMP },     { "???", AM_IMP },     { "SBC", AM_ZP_X },  { "INC", AM_ZP_X },  { "SMB7", AM_ZP },    // $F0 - $F7 
  { "SED", AM_IMP }, { "SBC", AM_ABS_Y },     { "PLX", AM_IMP },     { "???", AM_IMP },     { "???", AM_IMP },     { "SBC", AM_ABS_X }, { "INC", AM_ABS_X }, { "BBS7", AM_REL }    // $F8 - $FF
};

const AddressModeInfo ADDRESS_MODE_INFO[] = {
  { "%s $%04x", 2 },         // AM_ABS         Absolute                    a
  { "%s ($%04x,X)", 2 },     // AM_ABS_X_ID    Absolute Indexed Indirect   (a,x)
  { "%s $%04x,X", 2 },       // AM_ABS_X       Absolute Indexed with X     a,x
  { "%s $%04x,Y", 2 },       // AM_ABS_Y       Absolute Indexed with Y     a,y
  { "%s ($%04x)", 2 },       // AM_ABS_IDR     Absolute Indirect           (a)
  { "%s A", 2 },             // AM_ACC         Accumulator                 A
  { "%s #$%02hx", 1 },       // AM_IMM         Immediate Addressing        #
  { "%s", 0 },               // AM_IMP         Implied                     i
  { "%s $%02hx", 1 },        // AM_REL         Program Counter Relative    r
  { "%s $00%02hx", 1 },      // AM_ZP          Zero Page                   zp
  { "%s ($00%02hx,X)", 1 },  // AM_ZP_X_IDR    Zero Page Indexed Indirect  (zp,x)
  { "%s $00%02hx,X", 1 },    // AM_ZP_X        Zero Page Indexed with X    zp,x
  { "%s $00%02hx,Y", 1 },    // AM_ZP_Y        Zero Page Indexed with Y    zp,y
  { "%s ($00%02hx)", 1 },    // AM_ZP_IDR      Zero Page Indirect          (zp)  
  { "%s ($00%02hx),Y", 1 }   // AM_ZP_IDR_Y    Zero Page Indirect Indexed  (zp),y
};

bool readingOperand = false;
uint8_t opcode = 0;
uint16_t operand = 0;
uint16_t operationStartAddress = 0;
int operandSize = 0;
int operandBytesRead = 0;
char operationIndicator = ' ';

char operationBuffer[50];

char* updateCurrentOperation(uint16_t address, uint8_t data, bool sync) {
  if (!sync && !readingOperand) operationIndicator = ' '; // if the last operation was the final read of the operation, then reset the indicator
  if (readingOperand) operationIndicator = '|';

  // Update the operand if we're still reading and the address is within the expected range.
  // This range check ensures we don't accidentally update the operand when the stack is being updated, e.g.
  if (readingOperand && operationStartAddress < address && address <= (operationStartAddress + operandSize)) {
    operand = (operand | (data << (8*operandBytesRead)));
    operandBytesRead += 1;

    if (operandBytesRead >= operandSize) {
      readingOperand = false;
      operationIndicator = '\\';

      sprintf(operationBuffer, ADDRESS_MODE_INFO[OP_CODES[opcode].addressMode].form, OP_CODES[opcode].mnemonic, operand);
      return operationBuffer;
    }
  }

  if (sync) {
    opcode = data;
    operationIndicator = '*';

    int addressMode = OP_CODES[opcode].addressMode;
    if (addressMode == AM_IMP) {
      // Implied address mode means no operand, so we can return the mnemonic right away.
      return OP_CODES[opcode].mnemonic;
    }
    else {
      readingOperand = true;
      operandSize = ADDRESS_MODE_INFO[addressMode].operandSize;
      operand = 0;
      operandBytesRead = 0;
      operationStartAddress = address;
    }
  }

  return "";
}

char getOperationIndicator(bool sync) {
  return operationIndicator;
}




