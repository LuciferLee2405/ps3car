#include <TFT_eSPI.h>
#include <SPI.h>

// Define UART pins (GPIO 25 for RX, GPIO 26 for unused TX)
#define RX_PIN 25
#define TX_PIN 26
#define BAUD_RATE 9600

TFT_eSPI tft = TFT_eSPI();

void setup() {
  // Initialize USB serial for debugging if needed
  Serial.begin(115200);

  // Initialize hardware Serial2 on Pin 25 at 9600 baud
  Serial2.begin(BAUD_RATE, SERIAL_8N1, RX_PIN, TX_PIN);

  // Initialize the 240x135 display
  tft.init();
  tft.setRotation(1); // Landscape orientation (240x135)
  tft.fillScreen(TFT_BLACK);
  
  // Configure text styling
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(2);      // Readable font size (approx. 20 chars wide, 8 lines high)
  tft.setTextWrap(true);   // Wrap text automatically at screen edge
  tft.setCursor(0, 0);

  tft.println("Listening on Pin 25...");
  delay(1000);
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0);
}

void loop() {
  while (Serial2.available()) {
    char incomingChar = Serial2.read();

    // Clear screen and reset cursor if text reaches the bottom (135px height)
    if (tft.getCursorY() >= tft.height() - 16) {
      tft.fillScreen(TFT_BLACK);
      tft.setCursor(0, 0);
    }

    // Ignore carriage returns to prevent double-spacing
    if (incomingChar != '\r') {
      tft.print(incomingChar);
    }
  }
}