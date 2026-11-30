# ps3car

![GitHub License](https://img.shields.io/github/license/LuciferLee2405/ps3car)
![GitHub Release](https://img.shields.io/github/v/release/LuciferLee2405/ps3car)

Điều khiển xe robot bằng tay cầm PlayStation 3 DualShock.

## Tiến độ ngày 30/11/2026

Tai đã kết nối và điều khiển thành công tay cầm PS2! Điều thú vị là tay cầm không hoạt động khi sử dụng các chân kết nối cũ như trong dự án T300. Thay vào đó, Tai phải kết nối các chân analog A0 đến A3 với Arduino Leonardo.

![new robot](docs/2026-robot.jpg)

<img src="docs/display1.jpg" width="49%"> <img src="docs/display2.jpg" width="49%">

<img src="docs/display3.jpg" width="49%"> <img src="docs/display4.jpg" width="49%">

## Định hướng dự án

Xe robot được điều khiển bằng tay cầm PS3. Tín hiệu từ tay cầm được truyền đến màn hình T-Display, sau đó T-Display gửi dữ liệu qua kết nối serial đến Arduino với tốc độ 9600 baud.

Nhờ cách kết nối này, chúng ta chỉ cần hai dây tín hiệu nhưng vẫn còn đủ chân kết nối để điều khiển cánh tay robot bằng bốn động cơ servo.

Như các hình ảnh phía trên cho thấy, hiện tại chúng ta đã có thể điều khiển robot bằng tay cầm PS2, bao gồm cả việc điều chỉnh tốc độ di chuyển chậm và nhanh!

## Phần cứng và kết nối

Tai đang kiểm tra các điện trở 1 kΩ và 2 kΩ trên mạch điều khiển động cơ (motorshield) để xác nhận rằng ESP32 được bảo vệ khỏi tín hiệu điện áp 5 V từ Arduino.

### Đo điện áp và kiểm tra các chân kết nối

Các phép đo ban đầu được ghi lại như sau:

- Chân 1 và chân RX trên motorshield: 12,73 MΩ.
- Chân GND và chân RX trên motorshield: 12,59 MΩ.

Cần xác định chính xác chân RX trên T-Display để hoàn thiện sơ đồ kết nối.

Hình ảnh dưới đây minh họa bốn dây kết nối với T-Display.

## Phần mềm

### Bước 1: Kết nối thành công tay cầm với T-Display

![Success](docs/ps3car_1.jpg)

T-Display gửi dữ liệu từ tay cầm qua kết nối serial đến Arduino Leonardo. Arduino nhận và hiển thị các tín hiệu điều khiển trên màn hình LCD 1602 để kiểm tra.

## Các cột mốc phát triển

### Ngày 30/11/2026 – T-Display kết nối với Arduino Leonardo qua serial 9600 baud

Ban đầu, chúng ta chưa thể kết nối tay cầm DualShock 3 với T-Display. Tuy nhiên, chúng ta đã tạo được chương trình để T-Display gửi các tín hiệu điều khiển giả lập đến Arduino.

Arduino đã nhận được các tín hiệu này và hiển thị chúng trên màn hình LCD 1602.

Đây là bước quan trọng để kiểm tra việc truyền dữ liệu giữa hai bo mạch trước khi tích hợp tay cầm thực tế.

### Ngày 30/11/2026 – Xác nhận mạch chia điện áp 1 kΩ / 2 kΩ

Arduino Leonardo hoạt động với điện áp 5 V, trong khi T-Display chỉ sử dụng mức điện áp logic 3,3 V. Chúng ta có thể cấp nguồn cho T-Display từ Arduino vì T-Display có bộ ổn áp riêng để tạo ra điện áp 3,3 V. Ngoài ra, T-Display có thể gửi tín hiệu 3,3 V đến Arduino qua kết nối serial vì Arduino vẫn nhận mức điện áp này là HIGH.Tuy nhiên, không được kết nối trực tiếp tín hiệu HIGH 5 V từ Arduino đến T-Display, vì điều này có thể làm hỏng chip ESP32.

Vì vậy, ngày 23/11/2026, Tai được giao nhiệm vụ kiểm tra mạch chia điện áp để bảo vệ T-Display.

Robot T300 hiện tại, sử dụng Arduino và motorshield, cần có khả năng được điều khiển bằng tay cầm PS3. ESP32, cụ thể là T-Display, đảm nhiệm việc tiếp nhận và chuyển đổi tín hiệu điều khiển.

T-Display chỉ cần bốn dây kết nối với motorshield:

- 5V – nguồn điện.
- GND – nối đất.
- TX của T-Display → RX của Arduino (tín hiệu 3,3 V).
- TX của Arduino → RX của T-Display thông qua mạch chia điện áp 1 kΩ / 2 kΩ nối xuống GND.

Mạch chia điện áp giúp giảm tín hiệu HIGH 5 V từ Arduino xuống khoảng 3,3 V trước khi đưa vào ESP32.

### Đo kiểm ngày 24/11/2026

Tai đã sử dụng đồng hồ vạn năng để đo các kết nối và ghi lại kết quả trong ba commit:

- [1ad2eb2](https://github.com/LuciferLee2405/ps3car/commit/1ad2eb29e4c8d18f283471ee0e66b064da41c568)
- [d899144](https://github.com/LuciferLee2405/ps3car/commit/d899144931cb62ce9f479b8b9a92c21f4a9ee625)
- [e3112ee](https://github.com/LuciferLee2405/ps3car/commit/e3112ee52a971ac9aedc6e574514ba426c9399a6)

### Cải thiện kết nối ngày 30/11/2026

Do độ ẩm không khí cao ở Sài Gòn, một số bề mặt kim loại có thể hình thành lớp oxit làm giảm chất lượng tiếp xúc điện.

Sau khi kiểm tra và thiết lập lại các kết nối, chúng ta đã xác nhận được rằng:

- Chân 1 của Arduino (TX, được ghi nhãn RX trên đầu nối Bluetooth) kết nối với điện trở 1 kΩ.
- Đầu nối này cũng được nối xuống GND thông qua điện trở 2 kΩ.

Nhờ đó, khi Arduino xuất tín hiệu HIGH ở mức 5 V, điện áp được chia theo tỷ lệ 2 kΩ / 3 kΩ, chỉ còn khoảng 3,3 V tại đầu vào của T-Display.

Như vậy, ESP32 được bảo vệ an toàn khỏi tín hiệu 5 V!

### Ngày 25/11/2026 – Điều khiển robot bằng tay cầm PS2, bao gồm điều chỉnh tốc độ

Tai đã kết nối thành công tay cầm PS2 với Arduino.

Để làm được điều này, Tai phải thay đổi các chân kết nối sang các chân analog A0 đến A3, như đã được mô tả trong tài liệu của dự án T300.

Các chân kết nối của bộ thu tín hiệu tay cầm PS2:

- A0 – DAT
- A1 – CMD
- A2 – CS
- A3 – CLK

Chương trình hiện tại không chỉ cho phép điều chỉnh tốc độ di chuyển tiến và lùi một cách liên tục bằng cần analog bên trái, mà còn cho phép điều khiển hướng rẽ trái và phải.

Tất cả các tín hiệu điều khiển đều được hiển thị trên màn hình LCD 1602 để thuận tiện cho việc kiểm tra.

### Ngày 23/11/2026 – Kết nối tay cầm PS3 với T-Display

Chúng ta sử dụng công cụ SixAxis Pair Tool để đọc địa chỉ MAC Bluetooth của tay cầm PlayStation hoặc thay đổi địa chỉ này khi cần thiết.

Sau đó, chúng ta đã kết nối thành công tay cầm với T-Display và hiển thị các thông tin nhận được trên màn hình.

![Success](docs/ps3car_1.jpg)

Bước tiếp theo là truyền các tín hiệu điều khiển này đến Arduino. Arduino sẽ xử lý chúng và sử dụng kết quả để điều khiển các động cơ của robot.

## English

Controlling a robot car with a PS3 Dualshock controller.

## Progress 2026-11-30

Tai made the PS2 controller connect and work! Interestingly it does not work on the old assigned pins from [T300](https://marie-curie-stem.github.io/T300/) but he needed to connect the analog pins A0 to A3 with the Arduino Leonardo.

![new robot](docs/2026-robot.jpg)

<img src="docs/display1.jpg" width="49%"> <img src="docs/display2.jpg" width="49%">

<img src="docs/display3.jpg" width="49%"> <img src="docs/display4.jpg" width="49%">

## Vision

The robot car is controlled with the PS3 controller to the T-Display, which sends the signals as 9600 baud serial to the Arduino. This way we only need 2 wires and have enough pins to also control the robot arm with 4 servos. As seen above, with the PS2 controller we can already control the robot slow and fast!

## Hardware and Wiring

Tai is testing the 1kOhm/2kOhm of the motorshield to confirm the ESP32 is not destroyed by the 5 Volt signals of the Arduino.

Đo giá trị của các chân

  - Chân 1 và chân rx trên motorshield: 12,73 mega ohm(I dont know but the clock show that)
  - Chân GND và chân rx trên motorshield: 12,59 mega ohm(I dont know but the clock show that too)
  - Oh and what pin of t-display is rx???

For the connection we have a picture of the 4 wires on the T-Dispay

## Software

### Step 1: Successful connection of the remote controller to the T-Display

![Success](docs/ps3car_1.jpg)

### Step 2: 

TBD.

## Milestones

### 2026-11-30 T-Display connects to the Arduino Leonardo over 9600bps serial

We could not yet get the Dualshock 3 controller to connect to the T-Display. But we created a program for the T-Display to send possible controller input signals to the Arduino. And the Arduino was showing the received control signals on the 1602 LCD display. Below is the code:

``` c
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
```

And this is what the T-Display was sending:

``` c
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
```

### 2026-11-30 Confirmed voltage divider 1kOhm/2kOhm

The Arduino Leonardo operates with 5 Volt, while the T-Display only handles 3.3 Volt. We can power the T-Display from the Arduino, since the T-Display has a voltage regulator that generates its own 3.3 Volt. And we can send signals back over serial to the Arduino, since it still interprets a 3.3 Volt signal as High. But we can't send a High from the Arduino (5 Volt) directly to the T-Display, since it might damage the SoC. Therefore on 2026-11-23 Tai got the task to confirm the existense of a voltage divider:

The working T300 robot with an Arduino and Motorshield should be able to controlled from a PS3 controller. The translation is done by an ESP32, specifically a T-Display. The T-Display is only connected by 4 pins to the motorshield: 
- 5V
- GND
- TX of the T-Display to RX on the Arduino (3.3 Volt)
- TX of the Arduino to the RX of the T-Display over a 1 kOhm/ 2kOhm voltage divider to ground

The latter reduces a 5V high of the Arduino to a 3.3 Volt high at the input of the ESP32.

#### Measurement 2026-11-24

Tai measured the connection with the multimeter and documented his findings in three commits: [1ad2eb2](https://github.com/kreier/ps3car/commit/1ad2eb29e4c8d18f283471ee0e66b064da41c568), [d899144](https://github.com/kreier/ps3car/commit/d899144931cb62ce9f479b8b9a92c21f4a9ee625) and [e3112ee](https://github.com/kreier/ps3car/commit/e3112ee52a971ac9aedc6e574514ba426c9399a6)

Đo giá trị của các chân

- Chân 1 và chân rx trên motorshield: 12,73 mega ohm (I dont know but the clock show that)
- Chân GND và chân rx trên motorshield: 12,59 mega ohm (I dont know but the clock show that too)
- Oh and what pin of t-display is rx???

Well done!

#### Get better connections on 2026-11-30

With high humidity many metal surfaces create a resitive oxide layer here in Saigon. After reestablishing good connections we confirmed a 1 kOhm connection from pin 1 (TX of Arduino, labeled RX on the Bluetooth connector) and this connector itself connected to ground over a 2 kOhm resistor. A High on pin 1 with 5 Volt get's therefore divided 2kOhm/3kOhm from the total resistance, so only 3.3 Volt get connected to the T-Display. It is safe!

### 2026-11-25 Controlling the robot with the PS2 controller, including speed control

Tai managed to get the PS2 controller connected to the Arduino. He had to change the pins to the analog pins A0 ... A3 as documented in the T300 repository with commit [f60c01d](https://github.com/marie-curie-stem/T300/commit/f60c01db22c86781f8d096a5acb54b780abfa709)

Kết nối các chân của mạch tay cầm ps2(loại ban đầu được cấp) để có thể điều khiển:

- A0 - DAT
- A1 - CMD
- A2 - CS
- A3 - CLK

And the software not only gives analog speed control (slow forward/backward with the proportional analog controller left) but also analog left and right - and all inputs documented on the 1602 display! See here:

![new robot](docs/2026-robot.jpg)

<img src="docs/display1.jpg" width="49%"> <img src="docs/display2.jpg" width="49%">

<img src="docs/display3.jpg" width="49%"> <img src="docs/display4.jpg" width="49%">

### 2026-11-23 Connecting the PS3 controller to the T-Display

You need the [SixAxis Pair tool](https://sixaxispairtool.en.lo4d.com/windows) to read the Bluetooth MAC address of your DualShock 3 controller - or change it. After doing so we managed to connect and display the results on the T-Display:

![Success](docs/ps3car_1.jpg)

Here is the code:

``` C
#include <Ps3Controller.h>
#include <TFT_eSPI.h>

extern "C" bool btInUse() {
  return true;
}

// Replace with the MAC address stored in your PS3 controller
// const char* PS3_MAC = "01:02:03:04:05:06";
// const char* PS3_MAC = "38:4F:F0:65:85:39";
const char* PS3_MAC = "10:52:1c:66:50:7e";


TFT_eSPI tft = TFT_eSPI();

volatile bool dataUpdated = false;
volatile bool stateChanged = true;
bool isConnected = false;

unsigned long lastDraw = 0;
const unsigned long DRAW_INTERVAL_MS = 40; // ~25 FPS to prevent flicker

void notify() {
  dataUpdated = true;
}

void onConnect() {
  isConnected = true;
  stateChanged = true;
  Ps3.setPlayer(1); // Lights up LED 1 on the controller
}

void onDisconnect() {
  isConnected = false;
  stateChanged = true;
}

const char* getBatteryText(int bat) {
  switch (bat) {
    case ps3_status_battery_charging: return "CHG";
    case ps3_status_battery_full:     return "FULL";
    case ps3_status_battery_high:     return "HIGH";
    case ps3_status_battery_low:      return "LOW";
    case ps3_status_battery_dying:    return "DYING";
    case ps3_status_battery_shutdown: return "OFF";
    default:                          return "---";
  }
}

void drawStickBox(int x, int y, int size, int8_t sx, int8_t sy, const char* label) {
  // Clear interior of box
  tft.fillRect(x + 1, y + 1, size - 2, size - 2, TFT_BLACK);
  tft.drawRect(x, y, size, size, TFT_DARKGREY);

  // Center crosshair
  int cx = x + size / 2;
  int cy = y + size / 2;
  tft.drawFastHLine(x + 2, cy, size - 4, 0x2104);
  tft.drawFastVLine(cx, y + 2, size - 4, 0x2104);

  // Map -128..127 to box coordinates
  int dotX = map(sx, -128, 127, x + 4, x + size - 5);
  int dotY = map(sy, -128, 127, y + 4, y + size - 5);
  tft.fillCircle(dotX, dotY, 3, TFT_CYAN);

  // Label below box
  tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  tft.setTextDatum(TC_DATUM);
  tft.drawString(label, cx, y + size + 3, 1);
}

void drawWaitingScreen() {
  tft.fillScreen(TFT_BLACK);
  tft.fillRect(0, 0, 240, 22, TFT_NAVY);
  tft.setTextColor(TFT_WHITE, TFT_NAVY);
  tft.setTextDatum(ML_DATUM);
  tft.drawString("PS3 DUALSHOCK 3", 8, 11, 2);

  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Waiting for controller...", 120, 58, 2);

  tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  tft.drawString("Target MAC:", 120, 86, 1);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString(PS3_MAC, 120, 102, 2);
  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.drawString("Press the PS button to pair", 120, 124, 1);
}

void drawConnectedLayout() {
  tft.fillScreen(TFT_BLACK);
  tft.fillRect(0, 0, 240, 22, TFT_DARKGREEN);
  tft.setTextColor(TFT_WHITE, TFT_DARKGREEN);
  tft.setTextDatum(ML_DATUM);
  tft.drawString("PS3 CONNECTED", 8, 11, 2);
}

void updateControllerData() {
  // Battery status in header
  tft.setTextColor(TFT_WHITE, TFT_DARKGREEN);
  tft.setTextDatum(MR_DATUM);
  tft.setTextPadding(65);
  String batStr = String("BAT:") + getBatteryText(Ps3.data.status.battery);
  tft.drawString(batStr, 234, 11, 1);

  // Analog sticks (left & right boxes)
  int8_t lx = Ps3.data.analog.stick.lx;
  int8_t ly = Ps3.data.analog.stick.ly;
  int8_t rx = Ps3.data.analog.stick.rx;
  int8_t ry = Ps3.data.analog.stick.ry;

  drawStickBox(10, 30, 56, lx, ly, "L-STICK");
  drawStickBox(76, 30, 56, rx, ry, "R-STICK");

  // Numeric stick + trigger readouts on the right side
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextPadding(96);

  char buf[24];
  snprintf(buf, sizeof(buf), "L:%4d,%4d", lx, ly);
  tft.drawString(buf, 142, 32, 1);

  snprintf(buf, sizeof(buf), "R:%4d,%4d", rx, ry);
  tft.drawString(buf, 142, 46, 1);

  uint8_t l2 = Ps3.data.analog.button.l2;
  uint8_t r2 = Ps3.data.analog.button.r2;
  snprintf(buf, sizeof(buf), "L2:%3d R2:%3d", l2, r2);
  tft.drawString(buf, 142, 64, 1);

  // Simple L2 / R2 analog bars
  int l2Bar = map(l2, 0, 255, 0, 88);
  int r2Bar = map(r2, 0, 255, 0, 88);
  tft.drawRect(142, 76, 90, 6, TFT_DARKGREY);
  tft.fillRect(143, 77, l2Bar, 4, TFT_ORANGE);
  tft.fillRect(143 + l2Bar, 77, 88 - l2Bar, 4, TFT_BLACK);

  tft.drawRect(142, 85, 90, 6, TFT_DARKGREY);
  tft.fillRect(143, 86, r2Bar, 4, TFT_ORANGE);
  tft.fillRect(143 + r2Bar, 86, 88 - r2Bar, 4, TFT_BLACK);

  // Active buttons list along the bottom
  String btns = "";
  if (Ps3.data.button.cross)    btns += "X ";
  if (Ps3.data.button.circle)   btns += "O ";
  if (Ps3.data.button.square)   btns += "SQ ";
  if (Ps3.data.button.triangle) btns += "TR ";
  if (Ps3.data.button.up)       btns += "UP ";
  if (Ps3.data.button.down)     btns += "DN ";
  if (Ps3.data.button.left)     btns += "LT ";
  if (Ps3.data.button.right)    btns += "RT ";
  if (Ps3.data.button.l1)       btns += "L1 ";
  if (Ps3.data.button.r1)       btns += "R1 ";
  if (Ps3.data.button.l3)       btns += "L3 ";
  if (Ps3.data.button.r3)       btns += "R3 ";
  if (Ps3.data.button.select)   btns += "SEL ";
  if (Ps3.data.button.start)    btns += "STA ";
  if (Ps3.data.button.ps)       btns += "PS ";
  if (btns.length() == 0)       btns = "None";

  tft.drawFastHLine(0, 105, 240, TFT_DARKGREY);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextPadding(230);
  tft.drawString("BTN: " + btns, 8, 113, 2);
}

void setup() {
  Serial.begin(115200);

  tft.init();
  tft.setRotation(1); // Landscape (240x135)
  drawWaitingScreen();

  Ps3.attach(notify);
  Ps3.attachOnConnect(onConnect);
  Ps3.attachOnDisconnect(onDisconnect);
  // Ps3.begin(PS3_MAC);
  Ps3.begin();
  Serial.print("ESP32 BT MAC: ");
  Serial.println(Ps3.getAddress());

  Serial.println("Ready. Press the PS button on your controller.");
}

void loop() {
  if (stateChanged) {
    stateChanged = false;
    if (isConnected) {
      drawConnectedLayout();
      dataUpdated = true;
    } else {
      drawWaitingScreen();
    }
  }

  if (isConnected && dataUpdated && (millis() - lastDraw >= DRAW_INTERVAL_MS)) {
    dataUpdated = false;
    lastDraw = millis();
    updateControllerData();
  }
}
```

Now we need to send these signals to the Arduino. And there interpret it and use it to drive the motors.

## Supplied hardware

Tai received on 2026/11/23 at Hung Vuong 1:

- an original PS3 controller
- a working T-Display with ESP32 and 4 MB flash
- a multimeter on 2026/11/23 at Hung Vuong 1.

He already has:

- a caterpillar tank drivebase with Arduino Leonardo and motorshield
- a PS2 controller and wireless receiver
- powered by two 18650 batteries
- a small robotic arm from 3mm arcylic with 4 server motors
