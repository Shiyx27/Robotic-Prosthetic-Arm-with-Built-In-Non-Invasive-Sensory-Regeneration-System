// Pin Definition
const int SENSOR_PIN = A0; // Connect the sensor/resistor junction here
const int LED_PIN = 13;    // Built-in LED for visual feedback

void setup() {
  Serial.begin(9600);      // Start Serial Monitor
  pinMode(SENSOR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("RPS40ST Pressure Sensor Test Started...");
}

void loop() {
  // 1. Read the Raw Analog Value (0 - 1023)
  int fsrReading = analogRead(SENSOR_PIN); 

  // 2. Map to 0-100% "Squeeze Strength" for easier understanding
  int squeezePercent = map(fsrReading, 0, 1023, 0, 100);

  // 3. Print Data to Serial Monitor
  Serial.print("Raw Value: ");
  Serial.print(fsrReading);
  Serial.print("  |  Strength: ");
  Serial.print(squeezePercent);
  Serial.print("%  |  Status: ");

  // 4. Categorize the Pressure
  if (fsrReading < 10) {
    Serial.println("No Pressure");
    digitalWrite(LED_PIN, LOW); // LED OFF
  } else if (fsrReading < 200) {
    Serial.println("Light Touch");
    digitalWrite(LED_PIN, LOW);
  } else if (fsrReading < 600) {
    Serial.println("Medium Squeeze");
    digitalWrite(LED_PIN, HIGH); // LED ON
  } else {
    Serial.println("HARD PRESS!");
    digitalWrite(LED_PIN, HIGH);
  }

  delay(200); // Small delay to make text readable
}



/*Wiring Diagram (Voltage Divider)
This sensor changes its resistance when you press it. To read this with an Arduino, we use a "Voltage Divider" circuit.

Sensor Pin 1: Connect to Arduino 5V.

Sensor Pin 2: Connect to Arduino Analog Pin A0.

Resistor (10kΩ): Connect one leg to Arduino Analog Pin A0 (same hole as the sensor wire).

Resistor (Other leg): Connect to Arduino GND.

How to Test :

1) Upload the code.
2) Open the Serial Monitor (Top right magnifying glass icon or Ctrl+Shift+M).
3) Set the baud rate to 9600 (bottom right of the window).
4) Press the square sensor. You should see the values change from "No Pressure" to "Hard Press".*/
