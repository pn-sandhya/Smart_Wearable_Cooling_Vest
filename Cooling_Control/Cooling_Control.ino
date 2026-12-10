
#include <Arduino.h>

// --------------------------------
// PIN CONFIGURATION
// --------------------------------

#define PELTIER_PIN 18
#define FAN_PIN     19
#define BATTERY_PIN 34

// --------------------------------
// TEMPERATURE THRESHOLDS
// --------------------------------

const float TEMP_ON = 32.0;
const float TEMP_OFF = 29.0;

// Battery threshold
const float LOW_BATTERY = 10.5;

// Voltage divider values
const float R1 = 100000.0;
const float R2 = 33000.0;

// --------------------------------
// SYSTEM VARIABLES
// --------------------------------

float ambientTemp = 31.0;
float batteryVoltage = 12.0;

bool coolingState = false;
bool lowBattery = false;

// --------------------------------
// BATTERY MONITORING
// --------------------------------

float readBatteryVoltage()
{
  uint32_t milliVolts =
      analogReadMilliVolts(BATTERY_PIN);

  float adcVoltage = milliVolts / 1000.0;

  float battery = adcVoltage *
                  ((R1 + R2) / R2);

  return battery;
}

// --------------------------------
// COOLING CONTROL
// --------------------------------

void controlCooling()
{
  if (lowBattery)
  {
    coolingState = false;
  }

  else
  {
    if (ambientTemp >= TEMP_ON)
    {
      coolingState = true;
    }

    else if (ambientTemp <= TEMP_OFF)
    {
      coolingState = false;
    }
  }
}

// --------------------------------
// FAN AND PELTIER CONTROL
// --------------------------------

void controlFanAndPeltier()
{
  digitalWrite(
    PELTIER_PIN,
    coolingState ? HIGH : LOW
  );

  digitalWrite(
    FAN_PIN,
    coolingState ? HIGH : LOW
  );
}

// --------------------------------
// SETUP
// --------------------------------

void setup()
{
  Serial.begin(115200);

  pinMode(PELTIER_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);

  digitalWrite(PELTIER_PIN, LOW);
  digitalWrite(FAN_PIN, LOW);

  analogReadResolution(12);
  analogSetPinAttenuation(BATTERY_PIN, ADC_11db);

  Serial.println("COOLING AND POWER CONTROL");
  Serial.println("System Started");
}

// --------------------------------
// MAIN PROGRAM
// --------------------------------

void loop()
{
  // Read battery voltage
  batteryVoltage = readBatteryVoltage();

  // Check battery condition
  lowBattery = (batteryVoltage <= LOW_BATTERY);

  // Control cooling
  controlCooling();

  // Operate fan and Peltier outputs
  controlFanAndPeltier();

  // Display status in Serial Monitor
  Serial.println("-------------------------");

  Serial.print("Ambient Temperature: ");
  Serial.print(ambientTemp);
  Serial.println(" C");

  Serial.print("Battery Voltage: ");
  Serial.print(batteryVoltage);
  Serial.println(" V");

  Serial.print("Cooling Status: ");
  Serial.println(coolingState ? "ON" : "OFF");

  Serial.print("Peltier Status: ");
  Serial.println(coolingState ? "ON" : "OFF");

  Serial.print("Fan Status: ");
  Serial.println(coolingState ? "ON" : "OFF");

  if (lowBattery)
  {
    Serial.println("WARNING: LOW BATTERY!");
  }

  Serial.println("-------------------------");

  delay(2000);
}
