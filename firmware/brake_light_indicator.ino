#include <Wire.h>

// --- TUNING PARAMETERS ---
// Lower number = more sensitive (10000 = ~0.6g of braking force)
const int MAX_BRAKING_FORCE = 8000; 
const int MPU_ADDR = 0x68; // I2C address for MPU6050

// --- PIN DEFINITIONS ---
const int segmentPins[7] = {0, 1, 2, 3, 4, 5, 6}; 
const int unitsDigitPin = 8; 
const int tensDigitPin = 9;  
const int LED1 = 10;    
const int LED2 = 11;   
const int LED3 = 12;     

// 42056 Common Cathode Segment Map (.GFEDCBA)
const byte segment_map[10] = {
    0b00111111, // 0
    0b00000110, // 1
    0b01011011, // 2
    0b01001111, // 3
    0b01100110, // 4
    0b01101101, // 5
    0b01111101, // 6
    0b00000111, // 7
    0b01111111, // 8
    0b01101111  // 9
};

int32_t smoothed_force = 0; 

void setup() {
  // Initialize I2C Communication
  Wire.begin();
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00); 
  Wire.endTransmission(true);

  // Set Pin Modes
  for (int i = 0; i < 7; i++) {
    pinMode(segmentPins[i], OUTPUT);
  }
  pinMode(unitsDigitPin, OUTPUT);
  pinMode(tensDigitPin, OUTPUT);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
}

void drawSegments(byte pattern) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(segmentPins[i], bitRead(pattern, i));
  }
}

void loop() {
  // Read Raw Sensor Data (Y-axis)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3D); 
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 2, true); 
  
  int16_t raw_y = (Wire.read() << 8) | Wire.read();
  // The Directional Gate (Ignore Acceleration)
  int32_t directional_force = (raw_y < 0) ? 0 : raw_y;

  // Low-Pass Filter
  smoothed_force = ((smoothed_force * 3) + directional_force) / 4;

  // Map to 0-99%
  uint32_t percentage = (smoothed_force * 99) / MAX_BRAKING_FORCE;
  if (percentage > 99) percentage = 99; // Cap at 99%

  if (percentage > 60) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED3, HIGH);
  } else if (percentage > 40) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED3, LOW);
  } else if (percentage > 20) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
  } else {
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
  }

  // Multiplex the Displays
  for (int i = 0; i < 2; i++) {
    // --- TENS ---
    digitalWrite(unitsDigitPin, HIGH); 
    digitalWrite(tensDigitPin, LOW);  
    drawSegments(segment_map[percentage / 10]);
    delay(5);

    // --- UNITS ---
    digitalWrite(tensDigitPin, HIGH);  
    digitalWrite(unitsDigitPin, LOW);  
    drawSegments(segment_map[percentage % 10]);
    delay(5);
  }
}
