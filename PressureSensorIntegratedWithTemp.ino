#include <math.h>

// --- PIN DEFINITIONS ---
const int PIN_TEMP_SENSOR = A0;    // KY-013 Thermistor
const int PIN_PRESSURE_SENSOR = A1; // RPS40ST Pressure Sensor

// L298N Control Pins (Peltier)
const int PIN_ENA = 10; // PWM Speed
const int PIN_IN1 = 9;  // Direction 1
const int PIN_IN2 = 8;  // Direction 2

// --- SETTINGS ---
const float TARGET_TEMP = 25.0; // Goal Temperature (Celsius)

void setup() {
  Serial.begin(9600);
  
  // Setup L298N Pins
  pinMode(PIN_ENA, OUTPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  
  Serial.println("System Started: Peltier + Temp + Pressure");
}

void loop() {
  // ==========================================
  // 1. READ TEMPERATURE (KY-013)
  // ==========================================
  int rawTemp = analogRead(PIN_TEMP_SENSOR);
  double Temp;
  
  // Steinhart-Hart Equation
  Temp = log(10000.0 * ((1024.0 / rawTemp - 1))); 
  Temp = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * Temp * Temp )) * Temp );
  Temp = Temp - 273.15; // Convert to Celsius

  // ==========================================
  // 2. READ PRESSURE (RPS40ST)
  // ==========================================
  int rawPressure = analogRead(PIN_PRESSURE_SENSOR);
  int pressurePercent = map(rawPressure, 0, 1023, 0, 100);

  // ==========================================
  // 3. CONTROL PELTIER (Logic)
  // ==========================================
  // Safety: If pressure is applied (User touching), Turn ON Cooling?
  // Or purely Temperature based:
  
  if (Temp > TARGET_TEMP) {
    // Too Hot -> Turn ON Cooling
    digitalWrite(PIN_IN1, HIGH);
    digitalWrite(PIN_IN2, LOW);
    analogWrite(PIN_ENA, 200); // Speed (0-255)
    Serial.print("[COOLING ON] ");
  } 
  else {
    // Target reached -> Turn OFF
    digitalWrite(PIN_IN1, LOW);
    digitalWrite(PIN_IN2, LOW);
    analogWrite(PIN_ENA, 0);
    Serial.print("[IDLE]       ");
  }

  // ==========================================
  // 4. PRINT DATA
  // ==========================================
  Serial.print("Temp: ");
  Serial.print(Temp);
  Serial.print(" C  |  Pressure: ");
  Serial.print(pressurePercent);
  Serial.println("%");

  delay(1000);
}
