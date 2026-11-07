#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define DHTPIN 2
#define DHTTYPE DHT11

#define LED 8
#define BUZZER 9
#define BATTERY A0

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);

  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (1);
  }

  display.clearDisplay();
}

void loop() {
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();

  int sensorValue = analogRead(BATTERY);

  // Example voltage calculation for a 2:1 divider
  float battery = sensorValue * (5.0 / 1023.0) * 2;

  if (isnan(temp) || isnan(humidity)) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.println("Sensor Error");
    display.display();
    delay(2000);
    return;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("SYSTEM MONITOR");

  display.setCursor(0, 15);
  display.print("Temp: ");
  display.print(temp);
  display.println(" C");

  display.setCursor(0, 27);
  display.print("Humidity: ");
  display.print(humidity);
  display.println(" %");

  display.setCursor(0, 39);
  display.print("Battery: ");
  display.print(battery);
  display.println(" V");

  display.display();

  // Alert conditions
  if (temp > 40 || humidity > 80 || battery < 3.3) {
    digitalWrite(LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }
  else {
    digitalWrite(LED, LOW);
    digitalWrite(BUZZER, LOW);
  }

  delay(2000);
}
