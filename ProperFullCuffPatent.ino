#include <math.h>

// ==========================================
//               PIN DEFINITIONS
// ==========================================
const int PIN_TEMP     = A0; 
const int PIN_FSR      = A1; // Pressure Sensor
const int PIN_AIR_SCK  = 2;  
const int PIN_AIR_DT   = 3;  

const int PIN_PELT_PWM = 10; 
const int PIN_PELT_IN1 = 9;  
const int PIN_PELT_IN2 = 8;  

const int PIN_PNEU_PWM = 5;  
const int PIN_PUMP     = 7;  // Pump Control
const int PIN_VALVE    = 6;  // Valve Control

// ==========================================
//               SETTINGS
// ==========================================
const float TEMP_NEUTRAL_HIGH = 26.0; 
const float TEMP_NEUTRAL_LOW  = 24.0; 
const float TEMP_MAX_SAFETY   = 45.0; 
const float TEMP_MIN_SAFETY   = 10.0; 

// *** TUNING: Increase this if pump runs by itself! ***
const int PRESSURE_THRESHOLD = 200; // Was 50. Now 200 means "Real Squeeze Only"

long AIR_OFFSET = 0; 

void setup() {
  Serial.begin(9600);
  pinMode(PIN_PELT_PWM, OUTPUT); pinMode(PIN_PELT_IN1, OUTPUT); pinMode(PIN_PELT_IN2, OUTPUT);
  pinMode(PIN_PNEU_PWM, OUTPUT); pinMode(PIN_PUMP, OUTPUT); pinMode(PIN_VALVE, OUTPUT);
  pinMode(PIN_AIR_SCK, OUTPUT); pinMode(PIN_AIR_DT, INPUT);
  
  delay(1000);
  AIR_OFFSET = readHX710B();
  Serial.println("--- SYSTEM READY ---");
}

void loop() {
  // 1. SENSOR READINGS
  int rawTemp = analogRead(PIN_TEMP);
  double Temp = log(10000.0 * ((1024.0 / rawTemp - 1))); 
  Temp = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * Temp * Temp )) * Temp );
  Temp = Temp - 273.15; 

  int pressureInput = analogRead(PIN_FSR); 
  long rawAir = readHX710B();
  long currentSuction = abs(rawAir - AIR_OFFSET); 
  
  // 2. THERMAL MIRROR (Same as before)
  if (Temp > TEMP_MAX_SAFETY) {
    digitalWrite(PIN_PELT_IN1, HIGH); digitalWrite(PIN_PELT_IN2, LOW); analogWrite(PIN_PELT_PWM, 200);
  }
  else if (Temp < TEMP_MIN_SAFETY) {
    digitalWrite(PIN_PELT_IN1, LOW); digitalWrite(PIN_PELT_IN2, HIGH); analogWrite(PIN_PELT_PWM, 200);
  }
  else if (Temp > TEMP_NEUTRAL_HIGH) {
    digitalWrite(PIN_PELT_IN1, LOW); digitalWrite(PIN_PELT_IN2, HIGH); analogWrite(PIN_PELT_PWM, 150);
  }
  else if (Temp < TEMP_NEUTRAL_LOW) {
    digitalWrite(PIN_PELT_IN1, HIGH); digitalWrite(PIN_PELT_IN2, LOW); analogWrite(PIN_PELT_PWM, 150);
  }
  else {
    digitalWrite(PIN_PELT_IN1, LOW); digitalWrite(PIN_PELT_IN2, LOW); analogWrite(PIN_PELT_PWM, 0);
  }

  // 3. PNEUMATIC CONTROL (Strict Trigger)
  // ONLY run if pressure is definitively higher than threshold
  if (pressureInput > PRESSURE_THRESHOLD) {
    // --- MODE: SUCKING ---
    digitalWrite(PIN_PUMP, HIGH);  // Pump ON
    digitalWrite(PIN_VALVE, LOW);  // Valve CLOSED (Seal the vacuum)
    
    // Proportional Speed (Stronger press = Faster suck)
    int pumpSpeed = map(pressureInput, PRESSURE_THRESHOLD, 1023, 150, 255);
    analogWrite(PIN_PNEU_PWM, pumpSpeed);
  } 
  else {
    // --- MODE: IDLE / VENT ---
    digitalWrite(PIN_PUMP, LOW);   // Pump OFF
    digitalWrite(PIN_VALVE, HIGH); // Valve OPEN (Let air back in)
    analogWrite(PIN_PNEU_PWM, 255); // Power needed to hold valve open
  }

  // 4. DISPLAY
  Serial.print("Temp: "); Serial.print(Temp, 1);
  Serial.print(" | Pressure: "); Serial.print(pressureInput);
  Serial.print(" | Suction: "); Serial.println(currentSuction);
  
  delay(100);
}

long readHX710B() {
  long count = 0;
  while (digitalRead(PIN_AIR_DT)); 
  for (int i = 0; i < 24; i++) {
    digitalWrite(PIN_AIR_SCK, HIGH);
    count = count << 1;
    digitalWrite(PIN_AIR_SCK, LOW);
    if (digitalRead(PIN_AIR_DT)) count++;
  }
  digitalWrite(PIN_AIR_SCK, HIGH); digitalWrite(PIN_AIR_SCK, LOW);
  if (count & 0x800000) count |= 0xFF000000;
  return count;
}
