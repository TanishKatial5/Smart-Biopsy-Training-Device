/*
 * Smart Biopsy Training Device
 * Real-time feedback and active guidance for needle insertion training
 * 
 * Hardware:
 * - Arduino Nano
 * - 2x MPU-6050 IMU sensors (I2C addresses: 0x68, 0x69)
 * - FSR (Force-Sensing Resistor) on A0
 * - Stepper Motor on pins 8, 9, 10, 11
 * - LCD Display (I2C)
 * - LED warning on pin 13
 */

#include <Wire.h>
#include <MPU6050.h>
#include <LiquidCrystal_I2C.h>
#include <Stepper.h>

// ==================== HARDWARE SETUP ====================
MPU6050 needleIMU(0x68);  // IMU attached to needle
MPU6050 handIMU(0x69);    // IMU attached to hand/grip
LiquidCrystal_I2C lcd(0x27, 16, 2);  // 16x2 LCD display

const int FSR_PIN = A0;
const int LED_PIN = 13;
const int STEPS_PER_REV = 200;

Stepper motor(STEPS_PER_REV, 8, 9, 10, 11);

// ==================== PARAMETERS ====================
const float TARGET_ANGLE = 52.5;     // Target insertion angle (degrees)
const float ANGLE_TOLERANCE = 7.5;   // Correction threshold (degrees)
const float FORCE_THRESHOLD = 5.0;   // Maximum safe force (Newtons)

// PI Controller gains
const float KP = 1.2;    // Proportional gain
const float KI = 0.5;    // Integral gain

// FSR calibration (adjust based on your sensor)
const float FSR_0N = 100.0;    // ADC reading at 0N
const float FSR_2N = 500.0;    // ADC reading at 2N

// ==================== GLOBAL VARIABLES ====================
float needleAngle = 0;
float handAngle = 0;
float force = 0;
float integralError = 0;
unsigned long lastTime = 0;
bool activeGuidanceEnabled = true;  // Set false for feedback-only mode

// ==================== SETUP ====================
void setup() {
  Serial.begin(9600);
  Wire.begin();
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Biopsy Trainer");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  
  // Initialize IMU sensors
  needleIMU.initialize();
  handIMU.initialize();
  
  if (!needleIMU.testConnection() || !handIMU.testConnection()) {
    lcd.clear();
    lcd.print("IMU Error!");
    while(1);  // Halt if IMU not connected
  }
  
  // Setup motor
  motor.setSpeed(60);  // RPM
  
  // Setup LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  // Calibration phase
  delay(1000);
  calibrateSensors();
  
  lcd.clear();
  lcd.print("Ready!");
  delay(1000);
  
  lastTime = millis();
}

// ==================== MAIN LOOP ====================
void loop() {
  unsigned long currentTime = millis();
  float dt = (currentTime - lastTime) / 1000.0;  // Time in seconds
  lastTime = currentTime;
  
  // Read all sensors
  readSensors();
  
  // Calculate angle error
  float angleError = TARGET_ANGLE - needleAngle;
  
  // Update PI controller
  if (activeGuidanceEnabled && abs(angleError) > ANGLE_TOLERANCE) {
    correctAngle(angleError, dt);
  }
  
  // Safety checks and warnings
  checkSafety();
  
  // Update display
  updateDisplay();
  
  // Send data to Serial for monitoring
  printData();
  
  delay(50);  // 20 Hz update rate
}

// ==================== SENSOR FUNCTIONS ====================
void readSensors() {
  // Read needle IMU
  int16_t ax, ay, az;
  int16_t gx, gy, gz;
  
  needleIMU.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  needleAngle = calculateAngle(ax, ay, az);
  
  // Read hand IMU
  handIMU.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  handAngle = calculateAngle(ax, ay, az);
  
  // Read FSR and convert to force
  int fsrReading = analogRead(FSR_PIN);
  force = mapForce(fsrReading);
}

float calculateAngle(int16_t ax, int16_t ay, int16_t az) {
  // Calculate pitch angle from accelerometer
  float angle = atan2(ay, sqrt(ax*ax + az*az)) * 180.0 / PI;
  return angle;
}

float mapForce(int adcValue) {
  // Linear interpolation between calibration points
  if (adcValue <= FSR_0N) return 0.0;
  
  float slope = 2.0 / (FSR_2N - FSR_0N);  // 2N over the range
  float force = slope * (adcValue - FSR_0N);
  
  return constrain(force, 0.0, 10.0);  // Cap at 10N
}

void calibrateSensors() {
  lcd.clear();
  lcd.print("Calibrating...");
  lcd.setCursor(0, 1);
  lcd.print("Keep level");
  
  // Take multiple readings for averaging
  float sumNeedle = 0, sumHand = 0;
  int samples = 100;
  
  for (int i = 0; i < samples; i++) {
    int16_t ax, ay, az, gx, gy, gz;
    
    needleIMU.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
    sumNeedle += calculateAngle(ax, ay, az);
    
    handIMU.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
    sumHand += calculateAngle(ax, ay, az);
    
    delay(10);
  }
  
  // Store calibration offsets (if needed)
  lcd.clear();
  lcd.print("Calibrated!");
  delay(1000);
}

// ==================== CONTROL FUNCTIONS ====================
void correctAngle(float error, float dt) {
  // PI Controller
  integralError += error * dt;
  
  // Anti-windup: limit integral term
  integralError = constrain(integralError, -50, 50);
  
  float correction = KP * error + KI * integralError;
  
  // Convert correction to motor steps
  int steps = (int)(correction * 2);  // Scaling factor
  steps = constrain(steps, -20, 20);  // Limit max steps per iteration
  
  if (steps != 0) {
    motor.step(steps);
  }
}

void checkSafety() {
  bool warning = false;
  
  // Check force threshold
  if (force > FORCE_THRESHOLD) {
    warning = true;
  }
  
  // Check angle deviation
  float angleError = abs(TARGET_ANGLE - needleAngle);
  if (angleError > 15.0) {  // Major deviation warning
    warning = true;
  }
  
  // Update LED
  digitalWrite(LED_PIN, warning ? HIGH : LOW);
}

// ==================== DISPLAY FUNCTIONS ====================
void updateDisplay() {
  lcd.clear();
  
  // Line 1: Angle information
  lcd.setCursor(0, 0);
  lcd.print("A:");
  lcd.print(needleAngle, 1);
  lcd.print((char)223);  // Degree symbol
  lcd.print(" E:");
  lcd.print(TARGET_ANGLE - needleAngle, 1);
  
  // Line 2: Force information
  lcd.setCursor(0, 1);
  lcd.print("F:");
  lcd.print(force, 2);
  lcd.print("N");
  
  // Warning indicator
  if (force > FORCE_THRESHOLD || abs(TARGET_ANGLE - needleAngle) > 10) {
    lcd.setCursor(13, 1);
    lcd.print("!");
  }
  
  // Mode indicator
  lcd.setCursor(15, 0);
  lcd.print(activeGuidanceEnabled ? "A" : "F");  // A=Active, F=Feedback
}

void printData() {
  // Send data over Serial for monitoring/logging
  Serial.print("Time: ");
  Serial.print(millis() / 1000.0);
  Serial.print(" | Needle: ");
  Serial.print(needleAngle);
  Serial.print(" | Hand: ");
  Serial.print(handAngle);
  Serial.print(" | Force: ");
  Serial.print(force);
  Serial.print(" | Error: ");
  Serial.println(TARGET_ANGLE - needleAngle);
}

// ==================== UTILITY FUNCTIONS ====================
// Optional: Add button to switch modes
void checkModeSwitch() {
  // If you add a button on pin 7:
  // pinMode(7, INPUT_PULLUP);
  // if (digitalRead(7) == LOW) {
  //   activeGuidanceEnabled = !activeGuidanceEnabled;
  //   delay(500);  // Debounce
  // }
}
