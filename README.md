# ps3car

![GitHub License](https://img.shields.io/github/license/LuciferLee2405/ps3car)
![GitHub Release](https://img.shields.io/github/v/release/LuciferLee2405/ps3car)

## English

Controlling a robot car with a PS3 Dualshock controller.

## Progress 2026-11-30

Tai made the PS2 controller connect and work! Interestingly it does not work on the old assigned pins from [T300](https://marie-curie-stem.github.io/T300/) but he needed to connect the analog pins A0 to A3 with the Arduino Leonardo.

![new robot](docs/2026-robot.jpg)

<img src="docs/display1.jpg" width="49%"> <img src="docs/display2.jpg" width="49%">

<img src="docs/display3.jpg" width="49%"> <img src="docs/display4.jpg" width="49%">

## Vision

The working T300 robot with an Arduino and Motorshield should be able to controlled from a PS3 controller. The translation is done by an ESP32, specifically a T-Display. The T-Display is only connected by 4 pins to the motorshield: 
- 5V
- GND
- TX of the T-Display to RX on the Arduino (3.3 Volt)
- TX of the Arduino to the RX of the T-Display over a 1 kOhm/ 2kOhm voltage divider to ground

The latter reduces a 5V high of the Arduino to a 3.3 Volt high at the input of the ESP32.

## Documentation

Tai is testing the 1kOhm/2kOhm of the motorshield to confirm the ESP32 is not destroyed by the 5 Volt signals of the Arduino.

Đo giá trị của các chân

  - Chân 1 và chân rx trên motorshield: 12,73 mega ohm(I dont know but the clock show that)
  - Chân GND và chân rx trên motorshield: 12,59 mega ohm(I dont know but the clock show that too)
  - Oh and what pin of t-display is rx???

For the connection we have a picture of the 4 wires on the T-Dispay

*** IMAGE ***

## Software

### Step 1: Successful connection of the remote controller to the T-Display

![Success](docs/ps3car_1.jpg)

*** IMAGE ***

### Step 2: 

Program code to translate the inputs of the PS3 controller to the Arduino serial protocol

Code:

``` c
#define CODE T-Display

// and more to come
```

## Pictures and logic

To follow, written by Tai

## Signed out hardware

Tai received on 2026/11/23 at Hung Vuong 1:

- an original PS3 controller
- a working T-Display with ESP32 and 4 MB flash
- a multimeter on 2026/11/23 at Hung Vuong 1.

He already has:

- a caterpillar tank drivebase with Arduino Leonardo and motorshield
- a PS2 controller and wireless receiver
- powered by two 18650 batteries
- a small robotic arm from 3mm arcylic with 4 server motors
