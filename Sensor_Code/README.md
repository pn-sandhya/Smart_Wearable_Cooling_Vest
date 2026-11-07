This folder contains the DHT22 and DS18B20 sensor programs for the Smart Wearable Cooling Vest project.
1.#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define DHTPIN 4
#define DHTTYPE DHT22
#define ONE_WIRE_BUS 5

DHT dht(DHTPIN, DHTTYPE);

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature ds18b20(&oneWire);

void setup() {
Serial.begin(115200);

dht.begin();
ds18b20.begin();

Serial.println("Cooling Vest Sensor System");
}

void loop() {

// Read DHT22 sensor
float humidity = dht.readHumidity();
float ambientTemp = dht.readTemperature();

// Read DS18B20 sensor
ds18b20.requestTemperatures();
float vestTemp = ds18b20.getTempCByIndex(0);

// Handle DHT22 errors
if (isnan(humidity) || isnan(ambientTemp)) {
Serial.println("DHT22 Sensor Error!");
}
else {
Serial.print("Ambient Temperature: ");
Serial.print(ambientTemp);
Serial.println(" C");

Serial.print("Humidity: ");  
Serial.print(humidity);  
Serial.println(" %");

}

// Handle DS18B20 errors
if (vestTemp == DEVICE_DISCONNECTED_C) {
Serial.println("DS18B20 Sensor Error!");
}
else {
Serial.print("Vest Surface Temperature: ");
Serial.print(vestTemp);
Serial.println(" C");
}

Serial.println("-------------------");
delay(2000);
}
