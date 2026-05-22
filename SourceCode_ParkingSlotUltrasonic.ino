// ================================
//   ARDUINO 1: 3-SLOT PARKING
//   Ultrasonic + LED Indicators
// ================================

// --- Slot 1 Pins ---
const int trigPin1 = 2;
const int echoPin1 = 3;
const int greenLED1 = 4;
const int yellowLED1 = 5;
const int redLED1 = 6;

// --- Slot 2 Pins ---
const int trigPin2 = 7;
const int echoPin2 = 8;
const int greenLED2 = 9;
const int yellowLED2 = 10;
const int redLED2 = 11;

// --- Slot 3 Pins ---
const int trigPin3 = 12;
const int echoPin3 = 13;
const int greenLED3 = A0;
const int yellowLED3 = A1;
const int redLED3 = A2;

// --- Pin Arrays ---
const int trigPins[3]   = {trigPin1,  trigPin2,  trigPin3};
const int echoPins[3]   = {echoPin1,  echoPin2,  echoPin3};
const int greenLEDs[3]  = {greenLED1, greenLED2, greenLED3};
const int yellowLEDs[3] = {yellowLED1,yellowLED2,yellowLED3};
const int redLEDs[3]    = {redLED1,   redLED2,   redLED3};

// --- Slot State Tracking ---
unsigned long greenStartTime[3] = {0, 0, 0};
bool greenActive[3] = {false, false, false};
bool systemOff[3]   = {false, false, false};

// ================================

void setup() {
  for (int i = 0; i < 3; i++) {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);
    pinMode(greenLEDs[i], OUTPUT);
    pinMode(yellowLEDs[i], OUTPUT);
    pinMode(redLEDs[i], OUTPUT);
  }
  Serial.begin(9600);
  Serial.println("=== 3-Slot Parking System Ready ===");
}

// ================================

int readDistance(int slot) {
  digitalWrite(trigPins[slot], LOW);
  delayMicroseconds(2);
  digitalWrite(trigPins[slot], HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPins[slot], LOW);

  long dur = pulseIn(echoPins[slot], HIGH);
  return dur * 0.034 / 2;
}

// ================================

void handleSlot(int slot) {
  if (systemOff[slot]) {
    digitalWrite(greenLEDs[slot],  LOW);
    digitalWrite(yellowLEDs[slot], LOW);
    digitalWrite(redLEDs[slot],    LOW);
    return;
  }

  int dist = readDistance(slot);

  Serial.print("Slot ");
  Serial.print(slot + 1);
  Serial.print(" -> ");
  Serial.print(dist);
  Serial.println(" cm");

  if (dist > 8) {
    // --- FAR: Yellow ON ---
    digitalWrite(yellowLEDs[slot], HIGH);
    digitalWrite(greenLEDs[slot],  LOW);
    digitalWrite(redLEDs[slot],    LOW);
    greenActive[slot] = false;
    greenStartTime[slot] = 0;

  } else if (dist > 3) {
    // --- PERFECT ZONE: Green ON ---
    digitalWrite(yellowLEDs[slot], LOW);
    digitalWrite(greenLEDs[slot],  HIGH);
    digitalWrite(redLEDs[slot],    LOW);

    if (!greenActive[slot]) {
      greenActive[slot] = true;
      greenStartTime[slot] = millis();
      Serial.print("Slot ");
      Serial.print(slot + 1);
      Serial.println(": Parked in zone! Waiting 5 seconds...");
    }

    // Auto off after 5 seconds
    if (millis() - greenStartTime[slot] >= 5000) {
      Serial.print("Slot ");
      Serial.print(slot + 1);
      Serial.println(": Successfully parked! Slot OFF.");
      systemOff[slot] = true;
    }

  } else {
    // --- TOO CLOSE: Red ON ---
    digitalWrite(yellowLEDs[slot], LOW);
    digitalWrite(greenLEDs[slot],  LOW);
    digitalWrite(redLEDs[slot],    HIGH);
    greenActive[slot] = false;
    greenStartTime[slot] = 0;
  }
}

// ================================

void loop() {
  for (int i = 0; i < 3; i++) {
    handleSlot(i);
  }
  delay(150);
}