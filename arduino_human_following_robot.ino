/*
 * ======================================================================================
 *  Project    : Arduino Uno Human Following Robot (Forward & Stop Only)
 *  Target     : Arduino Uno (ATmega328P)
 *  Sensors    : HC-SR04 Ultrasonic (Trig D9, Echo D10)
 *  Display    : 0.96" I2C OLED (SSD1306 128x64) - Only Shows Human Detected / Not Detected
 *  Motor IC   : L298N Dual H-Bridge (Forward & Stop Only)
 * ======================================================================================
 *
 *  PIN MAPPING:
 *  ------------
 *  0.96" I2C OLED:
 *    - VCC -> 5V
 *    - GND -> GND
 *    - SDA -> Pin A4
 *    - SCL -> Pin A5
 *
 *  HC-SR04 Ultrasonic Sensor:
 *    - VCC  -> 5V
 *    - GND  -> GND
 *    - Trig -> Pin D9
 *    - Echo -> Pin D10
 *
 *  L298N Motor Driver:
 *    - ENA (Left PWM)   -> Pin D5
 *    - IN1 (Left Fwd)   -> Pin D6
 *    - IN2 (Left Bwd)   -> Pin D7 (Kept LOW)
 *    - IN3 (Right Fwd)  -> Pin D8
 *    - IN4 (Right Bwd)  -> Pin D4 (Kept LOW)
 *    - ENB (Right PWM)  -> Pin D3
 *    - 12V Terminal     -> Battery (+)
 *    - GND Terminal     -> Battery (-) AND Arduino GND (Common Ground)
 *    - 5V Terminal      -> Arduino 5V pin
 * ======================================================================================
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C  // Default I2C address (0x3C or 0x3D)

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---------------- Ultrasonic Sensor Pins ----------------
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

// ---------------- L298N Motor Pins ----------------
const int ENA = 5;  // Left Motor Speed PWM (Pin D5)
const int IN1 = 6;  // Left Motor Forward
const int IN2 = 7;  // Left Motor Backward
const int IN3 = 8;  // Right Motor Forward
const int IN4 = 4;  // Right Motor Backward
const int ENB = 3;  // Right Motor Speed PWM (Pin D3)

// ---------------- Distance Thresholds (in cm) ----------------
const int STOP_CLOSE_DISTANCE = 15;  // < 15 cm : Human is right here -> STOP (Safe brake)
const int MAX_FOLLOW_DISTANCE = 50;  // 15 - 50 cm : Human detected -> Drive FORWARD
                                     // > 50 cm : Human not detected -> STOP

// ---------------- Motor Cruising Speed (0 - 255) ----------------
const int FORWARD_SPEED = 185; // Reliable torque for both TT gear motors

int currentDistance = 0;
bool humanDetected = false;

// Function declarations
int getDistance();
void updateRobotBehavior();
void moveForward(int speed);
void stopMotors();
void updateDisplay();

void setup() {
  Serial.begin(115200);
  Serial.println(F("--- Human Follower: Forward & Stop Only ---"));

  // Configure Ultrasonic Pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Configure Motor Pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Start with motors stopped
  stopMotors();

  // Initialize OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 OLED failed. Check A4 and A5."));
    while (true);
  }

  updateDisplay();
}

void loop() {
  // 1. Measure distance from ultrasonic sensor
  currentDistance = getDistance();

  // 2. Control motors (Forward or Stop only)
  updateRobotBehavior();

  // 3. Update OLED display (Shows only Human Detected / Not Detected)
  updateDisplay();

  delay(40); // 25Hz loop cycle
}

// ---------------- Read Distance in CM ----------------
int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 24ms pulseIn timeout (~4 meters)
  long duration = pulseIn(ECHO_PIN, HIGH, 24000);
  if (duration == 0) return 100;

  int dist = duration * 0.034 / 2;
  if (dist <= 0) dist = 100;
  return dist;
}

// ---------------- Robot Decision Logic (Forward & Stop Only) ----------------
void updateRobotBehavior() {
  // Human is detected if within active range (<= 50 cm)
  if (currentDistance > 0 && currentDistance <= MAX_FOLLOW_DISTANCE) {
    humanDetected = true;

    // If human is in front at a followable distance (15 cm to 50 cm) -> FORWARD
    if (currentDistance >= STOP_CLOSE_DISTANCE) {
      moveForward(FORWARD_SPEED);
      return;
    } else {
      // If human is closer than 15 cm -> STOP (Wait safely, do NOT reverse)
      stopMotors();
      return;
    }
  }

  // If human is out of range (> 50 cm) -> NOT DETECTED & STOP
  humanDetected = false;
  stopMotors();
}

// ---------------- Motor Drive Helpers (Forward & Stop Only) ----------------
void moveForward(int speed) {
  // Left Motor Forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, constrain(speed, 0, 255));

  // Right Motor Forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, constrain(speed, 0, 255));
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ---------------- OLED Display (Only Shows Human Detected or Not Detected) ----------------
void updateDisplay() {
  display.clearDisplay();

  if (humanDetected) {
    // Large, bold, centered: "HUMAN DETECTED"
    display.drawRect(2, 2, 124, 60, SSD1306_WHITE);
    display.drawRect(4, 4, 120, 56, SSD1306_WHITE);

    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);

    // Centered "HUMAN"
    display.setCursor(34, 14);
    display.print(F("HUMAN"));

    // Centered "DETECTED"
    display.setCursor(16, 36);
    display.print(F("DETECTED"));
  } else {
    // Large, bold, centered: "HUMAN NOT DETECTED"
    display.drawRect(2, 2, 124, 60, SSD1306_WHITE);

    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);

    // Centered "HUMAN"
    display.setCursor(34, 7);
    display.print(F("HUMAN"));

    // Centered "NOT"
    display.setCursor(46, 25);
    display.print(F("NOT"));

    // Centered "DETECTED"
    display.setCursor(16, 43);
    display.print(F("DETECTED"));
  }

  display.display();
}
