/*
 * Smart Irrigation System — Group Prototype Code (Arduino IDE)
 * Course: Innovation & Design Thinking Lab (AID 151)
 * Department of Applied Sciences, GNIOT, Greater Noida
 *
 * App Used: Arduino IDE
 * Connections:
 *   - Soil Moisture Sensor AO -> A3
 *   - Relay Module IN         -> Pin 6 (Active-LOW: LOW = Pump ON, HIGH = Pump OFF)
 */

int sensorPin = A3;
int relayPin = 6;
int water;

void setup()
{
  pinMode(relayPin, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  water = analogRead(sensorPin);

  Serial.println(water);

  if (water < 550)
  {
    digitalWrite(relayPin, LOW);  // Pump ON
  }
  else
  {
    digitalWrite(relayPin, HIGH); // Pump OFF
  }

  delay(1000);
}
