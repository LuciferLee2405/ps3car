#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize 16x2 I2C LCD at address 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Serial parsing buffer
const byte BUFFER_SIZE = 40;
char rxBuffer[BUFFER_SIZE];
byte rxIndex = 0;
bool receiving = false;

// Controller state variables
int lx = 0, ly = 0, rx = 0, ry = 0;
uint16_t btnMask = 0;
bool dataUpdated = false;

void setup() {
  // USB Serial for debugging (optional)
  Serial.begin(115200);
  
  // Hardware UART on Pins 0 (RX) and 1 (TX) for T-Display
  Serial1.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("PS3 Receiver");
  lcd.setCursor(0, 1);
  lcd.print("Waiting 9600...");
}

void loop() {
  readSerial1();

  if (dataUpdated) {
    updateDisplay();
    dataUpdated = false;
  }
}

void readSerial1() {
  while (Serial1.available() > 0) {
    char c = Serial1.read();

    if (c == '<') {
      receiving = true;
      rxIndex = 0;
    } 
    else if (c == '>' && receiving) {
      rxBuffer[rxIndex] = '\0'; // Null-terminate string
      receiving = false;
      parsePacket(rxBuffer);
    } 
    else if (receiving) {
      if (rxIndex < BUFFER_SIZE - 1) {
        rxBuffer[rxIndex++] = c;
      } else {
        // Buffer overflow protection
        receiving = false;
      }
    }
  }
}

void parsePacket(char* data) {
  int t_lx, t_ly, t_rx, t_ry;
  unsigned int t_mask;

  // Parse the 5 comma-separated integers
  if (sscanf(data, "%d,%d,%d,%d,%u", &t_lx, &t_ly, &t_rx, &t_ry, &t_mask) == 5) {
    lx = constrain(t_lx, -128, 127);
    ly = constrain(t_ly, -128, 127);
    rx = constrain(t_rx, -128, 127);
    ry = constrain(t_ry, -128, 127);
    btnMask = (uint16_t)t_mask;
    dataUpdated = true;
  }
}

void updateDisplay() {
  char line0[17];
  char line1[17];

  // Format Row 0: Left and Right Analog Sticks
  // %-4d pads numbers cleanly so old digits are overwritten
  char lStr[9], rStr[9];
  snprintf(lStr, sizeof(lStr), "%d,%d", lx, ly);
  snprintf(rStr, sizeof(rStr), "%d,%d", rx, ry);
  snprintf(line0, sizeof(line0), "L:%-6sR:%-6s", lStr, rStr);

  // Format Row 1: 4 Left (URDL), 4 Right (TCXS), and L1/L2/R1/R2
  char u = (btnMask & (1 << 0))  ? 'U' : '-';
  char r = (btnMask & (1 << 1))  ? 'R' : '-';
  char d = (btnMask & (1 << 2))  ? 'D' : '-';
  char l = (btnMask & (1 << 3))  ? 'L' : '-';

  char t = (btnMask & (1 << 4))  ? 'T' : '-';
  char c = (btnMask & (1 << 5))  ? 'C' : '-';
  char x = (btnMask & (1 << 6))  ? 'X' : '-';
  char s = (btnMask & (1 << 7))  ? 'S' : '-';

  char l1 = (btnMask & (1 << 8))  ? '1' : '-';
  char l2 = (btnMask & (1 << 9))  ? '2' : '-';
  char r1 = (btnMask & (1 << 10)) ? '1' : '-';
  char r2 = (btnMask & (1 << 11)) ? '2' : '-';

  snprintf(line1, sizeof(line1), "%c%c%c%c %c%c%c%c %c%c%c%c", 
           u, r, d, l, t, c, x, s, l1, l2, r1, r2);

  lcd.setCursor(0, 0);
  lcd.print(line0);
  lcd.setCursor(0, 1);
  lcd.print(line1);
}