# SMARTPARK - Arduino-Based Intelligent Parking Management System

An Arduino-based smart parking system with automated gate control, 
LCD display, and adaptive street lighting.

---

## Project Description

SMARTPARK is an Application Development Project built using two Arduino Uno 
units that work independently to manage a 3-slot parking system with an 
automated gate, real-time LCD display, and a photosensor-based street lighting system.

---

## System Components

### Arduino 1 - Parking Slot Controller
| Component | Quantity |
|-----------|----------|
| Arduino Uno | 1 |
| HC-SR04 Ultrasonic Sensor | 3 |
| Green LED | 3 |
| Yellow LED | 3 |
| Red LED | 3 |
| 220 Ohm Resistor | 9 |

### Arduino 2 - Gate Controller
| Component | Quantity |
|-----------|----------|
| Arduino Uno | 1 |
| IR Sensor | 2 |
| SG90 Servo Motor | 1 |
| LCD I2C 16x2 | 1 |
| LDR Photosensor | 1 |
| Street LED | 1 |
| 220 Ohm Resistor | 1 |
| 10K Ohm Resistor | 1 |

---

## Pin Layout

### Arduino 1 - Parking Slots
| Component | Slot 1 | Slot 2 | Slot 3 |
|-----------|--------|--------|--------|
| Trig | Pin 2 | Pin 7 | Pin 12 |
| Echo | Pin 3 | Pin 8 | Pin 13 |
| Green LED | Pin 4 | Pin 9 | A0 |
| Yellow LED | Pin 5 | Pin 10 | A1 |
| Red LED | Pin 6 | Pin 11 | A2 |

### Arduino 2 - Gate Controller
| Component | Pin |
|-----------|-----|
| IR Entry | Pin 3 |
| IR Exit | Pin 2 |
| Servo Motor | Pin 4 |
| Street LED | Pin 5 |
| LDR Photosensor | A0 |
| LCD SDA | A4 |
| LCD SCL | A5 |

---

## How It Works

### Parking Slots (Arduino 1)
- Yellow LED - Car is far (distance > 8cm)
- Green LED - Car is in perfect zone (3-8cm)
- Red LED - Car is too close (distance < 3cm)
- All OFF - Car parked for 5 seconds in green zone, slot locked

### Gate Control (Arduino 2)
- Entry IR detects car - Gate opens, slot count +1
- Exit IR detects car - Gate opens, slot count -1
- Parking full - Gate stays closed, LCD shows PARKING FULL
- Gate auto-closes after 3 seconds
- Street LED - Turns ON at night, OFF during day via LDR photosensor

---

## Libraries Required

Install these libraries in Arduino IDE before uploading:
- Servo (built-in)
- Wire (built-in)
- LiquidCrystal I2C by Frank de Brabander

To install:
1. Open Arduino IDE
2. Go to Sketch - Include Library - Manage Libraries
3. Search LiquidCrystal I2C
4. Install by Frank de Brabander

---

## How to Run

1. Clone or download this repository
2. Open Arduino1_ParkingSlots.ino in Arduino IDE
3. Select Arduino Uno as the board
4. Select the correct COM port
5. Click Upload
6. Repeat steps 2 to 5 for Arduino2_GateControl.ino
7. Wire both Arduinos according to the pin layout above
8. Power both Arduinos via USB or external power supply

---

## Developers

Information Technology Department
Application Development Project

---

## License

This project is for educational purposes only.
