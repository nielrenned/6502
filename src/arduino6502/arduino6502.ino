const int CPU_RW_PIN   = 24; // CPU output: 1 = read, 0 = write.
const int CPU_RDY_PIN  = 29; // CPU input: 1 = CPU ready, 0 = CPU paused.
const int CPU_BE_PIN   = 26; // CPU input: 1 = bus enabled, 0 = bus disabled. Data pins will be floating from CPU side when bus is disabled.
const int CPU_SYNC_PIN = 27; // CPU output: 1 = fetching instruction, 0 = not fetching instruction.
const int CLOCK_PIN    = 28; // System clock

const int EEPROM_WE_BAR = 25; // EEPROM input: 1 = write-disabled, 0 = write-enabled. A rising edge on this pin while output is disabled writes to the EEPROM.
const int EEPROM_OE_BAR = 23; // EEPROM input: 1 = output-disabled, 0 = output-enabled.
const int EEPROM_CE     = 36; // EEPROM input: 1 = chip-enabled, 0 = chip-disabled. Note: the actual EEPROM CE pin is inverted, but the Arduino pin is connected through an inverter.

// highest bit first
const int CPU_ADDR_PINS[]    = {36, 34, 32, 30, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53};
const int EEPROM_ADDR_PINS[] = {34, 32, 30, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53};
const int IO_PINS[]          = {38, 40, 42, 44, 46, 48, 50, 52};

// By default, we'll assume we're in normal operation mode, i.e. running 
// clock cycles and reading the address and data lines. However, if the
// command received is "WRITE", we will switch to writing mode and flash
// the EEPROM. The function that does the writing will be responsbile
// for resetting the pins to the reading state.

void setup() {
  // The clock, ready, bus-enable, and sync pins never change modes.
  pinMode(CLOCK_PIN, OUTPUT);
  digitalWrite(CLOCK_PIN, 0);

  pinMode(CPU_RDY_PIN, OUTPUT);
  digitalWrite(CPU_RDY_PIN, 1);
  
  pinMode(CPU_BE_PIN, OUTPUT);
  digitalWrite(CPU_BE_PIN, 1);

  pinMode(CPU_SYNC_PIN, INPUT);

  // We'll set the adddress/data lines to INPUT, enable the EEPROM output, and 
  // preset write-enable to high to really make sure we don't accidentally 
  // write to the EEPROM on startup.
  pinMode(CPU_RW_PIN, INPUT);
  for (int i = 0; i < 16; i++) pinMode(CPU_ADDR_PINS[i], INPUT);
  for (int i = 0; i < 8; i++)  pinMode(IO_PINS[i], INPUT);

  // The EEPROM output and write pins also never change modes.
  pinMode(EEPROM_OE_BAR, OUTPUT);
  digitalWrite(EEPROM_OE_BAR, 0);

  pinMode(EEPROM_WE_BAR, INPUT_PULLUP);
  pinMode(EEPROM_WE_BAR, OUTPUT);
  digitalWrite(EEPROM_WE_BAR, 1);

  Serial.begin(500000);
  while (!Serial) {;}
  Serial.setTimeout(1000000);
  Serial.println("READY");
}

void loop() {
  String command = Serial.readStringUntil('\n');

  if (command == "WRITE") {
    writeEEPROM();
  } else if (command == "RUN") {
    while (true) {
      clockCycle();
    }
  } else if (command.startsWith("BREAK")) {
    uint16_t break_address = strtol(command.substring(6).c_str(), NULL, 16);
    runUntilAddress(break_address);
  } else {
    clockCycle();
  }  
}

void runUntilAddress(uint16_t break_address) {
  while (true) {
    // digitalWrite(CLOCK_PIN, 1);

    // if (readCpuAddress() == break_address) {
    //   uint16_t address = readCpuAddress();
    //   uint8_t data = readData();
    //   bool sync = digitalRead(CPU_SYNC_PIN);
    //   bool read_write = digitalRead(CPU_RW_PIN);
    //   printOperationData(address, data, sync, read_write);
    //   digitalWrite(CLOCK_PIN, 0);
    //   return;
    // }

    // delayMicroseconds(1);
    // digitalWrite(CLOCK_PIN, 0);
    if (clockCycle() == break_address) {
      break;
    }
  }
}

uint16_t clockCycle() {
  uint16_t address;
  uint8_t data;
  bool sync;
  bool read_write;

  digitalWrite(CLOCK_PIN, 1);
  {
    address = readCpuAddress();
    data = readData();
    sync = digitalRead(CPU_SYNC_PIN);
    read_write = digitalRead(CPU_RW_PIN);
  }
  delayMicroseconds(1);
  digitalWrite(CLOCK_PIN, 0);

  printOperationData(address, data, sync, read_write);

  return address;
}

void printOperationData(uint16_t address, uint8_t data, bool sync, bool read_write) {
  char buffer[100];

  char* operationString = updateCurrentOperation(address, data, sync);

  char interpreted_data = ' ';
  if (32 <= data && data <= 127 && !sync) {
    interpreted_data = data;
  }

  sprintf(buffer, "%016d  %08d   %c %04x %c %02x (%c)    %s", 0, 0, getOperationIndicator(sync), address, read_write ? 'r' : 'W', data, interpreted_data, operationString);
  sprintBits(buffer, address, 16);
  sprintBits(buffer + 18, data, 8);
  Serial.println(buffer);
}

inline void sprintBits(char* buffer, unsigned int value, int size) {
  for (int i = 0; i < size; i++) {
    char digit = ((value & (1 << i)) == 0) ? '0' : '1';
    buffer[size-i-1] = digit;
  }
}

uint16_t readCpuAddress() {
  uint16_t address = 0;
  for (int i = 0; i < 16; i++) {
    int bit = (digitalRead(CPU_ADDR_PINS[i]) ? 1 : 0);
    address = (address << 1) + bit;
  }
  return address;
}

uint8_t readData() {
  uint8_t data = 0;
  for (int i = 0; i < 8; i++) {
    int bit = (digitalRead(IO_PINS[i]) ? 1 : 0);
    data = (data << 1) + bit;
  }
  return data;
}
