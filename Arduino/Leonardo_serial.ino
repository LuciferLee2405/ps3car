unsigned long counter = 0;

void setup() {
  // Initialize USB Serial (for PC Serial Monitor debugging)
  Serial.begin(9600);
  
  // Initialize Hardware UART on Pin 1 (TX) and Pin 0 (RX)
  Serial1.begin(9600);
}

void loop() {
  // Send counter out of Pin 1 (TX) to the T-Display
  Serial1.print("Count: ");
  Serial1.println(counter);

  // Mirror to USB Serial Monitor (optional)
  Serial.print("Sent -> Count: ");
  Serial.println(counter);

  counter++;
  delay(1000); // Wait 1 second
}