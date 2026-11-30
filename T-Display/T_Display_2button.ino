#include <Arduino.h>
#include <TFT_eSPI.h>

// UART2 pins (Pin 27 = TX -> Leonardo Pin 0 RX)
#define UART_TX_PIN 27
#define UART_RX_PIN 26

// Built-in LilyGO T-Display buttons (active LOW, external pull-ups on board)
#define BTN_LEFT_PIN  0
#define BTN_RIGHT_PIN 35

TFT_eSPI tft = TFT_eSPI();

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);

  pinMode(BTN_LEFT_PIN, INPUT);
  pinMode(BTN_RIGHT_PIN, INPUT);

  // Initialize T-Display TFT (Landscape 240x135, USB-C on the left)
  tft.init();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);

  tft.setTextSize(2);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setCursor(4, 4);
  tft.print("UART TEST: 9600 TX");

  tft.setTextSize(1);
  tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  tft.setCursor(4, 24);
  tft.print("Hold BTN 0 (L) or BTN 35 (R)");
  tft.drawFastHLine(0, 36, 240, TFT_DARKGREY);

  Serial.println("T-Display Button Test Ready. Transmitting on GPIO 27 @ 9600 baud.");
}

void updateDisplay(int lx, int ly, int rx, int ry, uint16_t mask, const char* packet) {
  tft.setTextSize(2);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setCursor(4, 42);
  tft.printf("L: %4d, %4d   ", lx, ly);

  tft.setCursor(4, 62);
  tft.printf("R: %4d, %4d   ", rx, ry);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(4, 84);
  tft.printf("%c%c%c%c %c%c%c%c %c%c%c%c  ",
             (mask & (1 << 0))  ? 'U' : '-',
             (mask & (1 << 1))  ? 'R' : '-',
             (mask & (1 << 2))  ? 'D' : '-',
             (mask & (1 << 3))  ? 'L' : '-',
             (mask & (1 << 4))  ? 'T' : '-',
             (mask & (1 << 5))  ? 'C' : '-',
             (mask & (1 << 6))  ? 'X' : '-',
             (mask & (1 << 7))  ? 'S' : '-',
             (mask & (1 << 8))  ? '1' : '-',
             (mask & (1 << 9))  ? '2' : '-',
             (mask & (1 << 10)) ? '1' : '-',
             (mask & (1 << 11)) ? '2' : '-');

  // Show exact raw packet sent over Serial2
  tft.setTextSize(1);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setCursor(4, 114);
  tft.printf("TX: %-28s", packet);
}

void loop() {
  static uint32_t lastTx = 0;
  static uint32_t lastUi = 0;
  static uint8_t step = 0;

  if (millis() - lastTx >= 40) {
    lastTx = millis();

    bool leftPressed  = (digitalRead(BTN_LEFT_PIN) == LOW);
    bool rightPressed = (digitalRead(BTN_RIGHT_PIN) == LOW);

    int lx = 0, ly = 0, rx = 0, ry = 0;
    uint16_t mask = 0;

    if (leftPressed || rightPressed) {
      step++;
    } else {
      step = 0;
    }

    // Left button simulates Left Stick movement + D-Pad (bits 0..3)
    if (leftPressed) {
      lx = (int)((step * 8) % 256) - 128;
      ly = 127 - (int)((step * 8) % 256);
      mask |= (1 << ((step / 8) % 4));
    }

    // Right button simulates Right Stick movement + Face/Shoulders (bits 4..11)
    if (rightPressed) {
      rx = (int)((step * 8) % 256) - 128;
      ry = 127 - (int)((step * 8) % 256);
      mask |= (1 << (4 + ((step / 8) % 8)));
    }

    char packet[40];
    snprintf(packet, sizeof(packet), "<%d,%d,%d,%d,%u>", lx, ly, rx, ry, mask);

    // 1. Send to Arduino Leonardo over GPIO 27
    Serial2.println(packet);

    // 2. Echo to USB Serial Monitor (~5 Hz when idle, full rate when pressed)
    if (leftPressed || rightPressed || (step == 0 && (millis() % 200 < 40))) {
      Serial.println(packet);
    }

    // 3. Update T-Display TFT screen every 80ms
    if (millis() - lastUi >= 80) {
      lastUi = millis();
      updateDisplay(lx, ly, rx, ry, mask, packet);
    }
  }
}