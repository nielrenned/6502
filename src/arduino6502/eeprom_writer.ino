const int EEPROM_PAGE_SIZE = 64;
const int KB_SIZE = 1024;

uint8_t one_kb[KB_SIZE];

void writeEEPROM() {
  // prepare for writing
  preparePinsForWriting();

  Serial.println("WRITE_READY");

  while (true) {
    String msg = Serial.readStringUntil('\n');
    if (msg.equals("WRITE_READY")) break;
  }

  for (int kb = 0; kb < 32; kb += 1) {
    Serial.print("KB");
    Serial.println(kb);

    Serial.readBytes(one_kb, KB_SIZE);
    for (uint16_t offset = 0; offset < KB_SIZE; offset += 64) {
      uint16_t base_address = (kb * KB_SIZE) + offset;
      uint8_t* page = one_kb + offset;
      writePage(base_address, page, EEPROM_PAGE_SIZE);
    }
    Serial.print(kb + 1);
    Serial.println("/32K written.");
  }
  Serial.println("WRITE COMPLETE");

  readAndPrint();
  Serial.println("DONE");

  resetPinsAfterWriting();
}

void preparePinsForWriting() {
  // disable the CPU
  digitalWrite(CPU_RDY_PIN, 0);
  digitalWrite(CPU_BE_PIN, 0);

  // permanently chip-enable the EEPROM
  pinMode(EEPROM_CE, OUTPUT);
  digitalWrite(EEPROM_CE, 1);

  // setup address lines for writing
  for (int i = 0; i < 15; i += 1) {
    pinMode(EEPROM_ADDR_PINS[i], OUTPUT);
    digitalWrite(EEPROM_ADDR_PINS[i], 0);
  }
}

void resetPinsAfterWriting() {
  // switch EEPROM back to reading mode
  digitalWrite(EEPROM_OE_BAR, 0);
  digitalWrite(EEPROM_WE_BAR, 1);

  // setup address lines for reading
  for (int i = 0; i < 16; i++) {
    pinMode(CPU_ADDR_PINS[i], INPUT);
  }

  // enable the CPU
  digitalWrite(CPU_RDY_PIN, 1);
  digitalWrite(CPU_BE_PIN, 1);
}

inline void readAndPrint() {
  Serial.print("First 256 bytes:");
  char buffer[4];
  for (uint16_t address = 0; address < 256; address += 1) {
    sprintf(buffer, "%02X ", readByte(address));
    if (address % 16 == 0) Serial.println();
    Serial.print(buffer);
  }
  Serial.println();
  Serial.println("Last 16 bytes:");
  for (uint16_t address = 0x7ff0; address < 0x8000; address += 1) {
    sprintf(buffer, "%02X ", readByte(address));
    Serial.print(buffer);
  }
  Serial.println();
}

inline void ioPinMode(uint8_t mode) {
  for (int i = 0; i < 8; i += 1) {
    pinMode(IO_PINS[i], mode);
  }
}

inline void setAddress(uint16_t address) {
  for (int i = 14; i >= 0; i -= 1) {
    digitalWrite(EEPROM_ADDR_PINS[i], address & 1);
    address = (address >> 1);
  }
}

uint8_t readByte(uint16_t address) {
  digitalWrite(EEPROM_WE_BAR, HIGH);
  ioPinMode(INPUT);
  digitalWrite(EEPROM_OE_BAR, LOW);

  setAddress(address);
  delay(1);

  uint8_t byte = 0;
  for (int i = 0; i < 8; i += 1) {
    byte = (byte << 1) + (digitalRead(IO_PINS[i]) ? 1 : 0);
  }
  return byte;
}

void writePage(uint16_t base_address, uint8_t page[], uint8_t page_len) {
  if (base_address & 0b111111 != 0) {
    char buffer[5];
    sprintf(buffer, "%04X", base_address);
    Serial.print("Page-write error: base address not aligned to 64 bytes (address=0x");
    Serial.print(buffer);
    Serial.println(")");
    return;
  }

  if (page_len > EEPROM_PAGE_SIZE) {
    Serial.print("Page-write error: page is longer than 64 bytes (len=");
    Serial.print(page_len);
    Serial.println(")");
    return;
  }

  digitalWrite(EEPROM_OE_BAR, HIGH);
  ioPinMode(OUTPUT);
  for (uint16_t offset = 0; offset < page_len; offset += 1) {
    setAddress(base_address + offset);
    delayMicroseconds(1);
    
    // write the data
    uint8_t byte = page[offset];
    for (int i = 7; i >= 0; i -= 1) {
      digitalWrite(IO_PINS[i], byte & 1);
      byte = (byte >> 1);
    }

    // create a rising-edge on write-enable
    digitalWrite(EEPROM_WE_BAR, LOW);
    delayMicroseconds(1);
    digitalWrite(EEPROM_WE_BAR, HIGH);
  }

  // verify write
  while(readByte(base_address + page_len - 1) != page[page_len - 1]) delay(1);
}