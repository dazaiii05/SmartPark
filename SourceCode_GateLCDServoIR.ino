// ================================
//   ARDUINO 2: GATE CONTROL
//   IR Entry + IR Exit
//   + LCD I2C
//   + LDR Street Light
//   COMPLETE FINAL CODE
// ================================

#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// --- LCD ---
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- IR Sensors ---
#define IR_ENTRY 3
#define IR_EXIT  2

// --- Servo ---
#define SERVO_PIN 4
Servo gateServo;

// --- Street LED ---
#define STREET_LED1 5

// --- LDR Photosensor ---
#define PHOTO_PIN       A0
#define LIGHT_THRESHOLD 450

// --- Slot Tracking ---
int availableSlots = 3;

// --- Gate State ---
bool gateOpen = false;
unsigned long gateOpenTime = 0;
const unsigned long GATE_OPEN_DURATION = 3000;

// --- Debounce ---
unsigned long lastEntryTrigger = 0;
unsigned long lastExitTrigger  = 0;
const unsigned long DEBOUNCE_DELAY = 3000;

// --- Stable Read Counters ---
int entryLowCount = 0;
int exitLowCount  = 0;
const int CONFIRM_COUNT = 25;

// --- Triggered Flags ---
bool entryTriggered = false;
bool exitTriggered  = false;

// --- Full Message State ---
bool showingFullMsg = false;
unsigned long fullMsgStartTime = 0;
const unsigned long FULL_MSG_DURATION = 3000;

// ================================

void updateLCD() {
  lcd.clear();
  delay(50);

  lcd.setCursor(0, 0);
  if (availableSlots == 0) {
    lcd.print("  PARKING FULL  ");
  } else {
    lcd.print("Available: ");
    lcd.print(availableSlots);
    lcd.print("/3     ");
  }

  lcd.setCursor(0, 1);
  if (gateOpen) {
    lcd.print("  GATE: OPEN    ");
  } else {
    lcd.print("  GATE: CLOSED  ");
  }
}

void showFullMessage() {
  lcd.clear();
  delay(50);
  lcd.setCursor(0, 0);
  lcd.print("  PARKING FULL  ");
  lcd.setCursor(0, 1);
  lcd.print(" CANNOT ENTER!  ");
  showingFullMsg = true;
  fullMsgStartTime = millis();
}

void openGate() {
  if (!gateOpen) {
    gateServo.write(90);
    gateOpen = true;
    gateOpenTime = millis();
    updateLCD();
  }
}

void closeGate() {
  gateServo.write(0);
  gateOpen = false;
  entryTriggered = false;
  exitTriggered  = false;
  entryLowCount  = 0;
  exitLowCount   = 0;
  updateLCD();
}

// ================================

void handleStreetLights() {
  int lightLevel = analogRead(PHOTO_PIN);

  if (lightLevel < LIGHT_THRESHOLD) {
    // Dark / Night = LED ON
    digitalWrite(STREET_LED1, HIGH);
  } else {
    // Bright / Day = LED OFF
    digitalWrite(STREET_LED1, LOW);
  }
}

// ================================

void setup() {
  pinMode(IR_ENTRY, INPUT_PULLUP);
  pinMode(IR_EXIT,  INPUT_PULLUP);

  pinMode(STREET_LED1, OUTPUT);
  digitalWrite(STREET_LED1, LOW);

  gateServo.attach(SERVO_PIN);
  gateServo.write(0);
  delay(500);

  Wire.begin();
  lcd.init();
  delay(100);
  lcd.backlight();
  delay(100);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  PARKING SYS   ");
  lcd.setCursor(0, 1);
  lcd.print("  STARTING...   ");
  delay(2000);

  updateLCD();
}

// ================================

void loop() {
  unsigned long now = millis();

  // --- Street Light ---
  handleStreetLights();

  // --- Full Message Timer ---
  if (showingFullMsg && (now - fullMsgStartTime >= FULL_MSG_DURATION)) {
    showingFullMsg = false;
    entryTriggered = false;
    lastEntryTrigger = now;
    updateLCD();
  }

  bool entryReading = digitalRead(IR_ENTRY) == HIGH;
  bool exitReading  = digitalRead(IR_EXIT)  == HIGH;

  // --- Entry Counter ---
  if (entryReading) {
    entryLowCount++;
    if (entryLowCount > CONFIRM_COUNT) entryLowCount = CONFIRM_COUNT;
  } else {
    entryLowCount = 0;
  }

  // --- Exit Counter ---
  if (exitReading && entryLowCount == 0) {
    exitLowCount++;
    if (exitLowCount > CONFIRM_COUNT) exitLowCount = CONFIRM_COUNT;
  } else {
    exitLowCount = 0;
  }

  // --- Entry Confirmed = ADD slot ---
  if (entryLowCount >= CONFIRM_COUNT &&
      !entryTriggered &&
      !gateOpen &&
      !showingFullMsg &&
      (now - lastEntryTrigger > DEBOUNCE_DELAY)) {

    lastEntryTrigger = now;
    entryTriggered = true;
    exitLowCount = 0;

    if (availableSlots < 3) {
      availableSlots++;  // ✅ entry = add slot
    }
    openGate();
  }

  // --- Exit Confirmed = MINUS slot ---
  if (exitLowCount >= CONFIRM_COUNT &&
      !exitTriggered &&
      !entryTriggered &&
      !gateOpen &&
      (now - lastExitTrigger > DEBOUNCE_DELAY)) {

    lastExitTrigger = now;
    exitTriggered = true;
    entryLowCount = 0;

    if (availableSlots > 0) {
      availableSlots--;  // ✅ exit = minus slot
      openGate();
    } else {
      showFullMessage();  // full = gate stays closed
    }
  }

  // --- Auto close after 3 seconds ---
  if (gateOpen && (now - gateOpenTime >= GATE_OPEN_DURATION)) {
    closeGate();
  }

  delay(50);
}