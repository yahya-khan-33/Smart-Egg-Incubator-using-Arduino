#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// -------- Pin Definitions --------
#define DHTPIN 2
#define DHTTYPE DHT11      // Use DHT22 if available
#define RELAY_PIN 8

// -------- Objects ---------------
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// -------- Variables -------------
float temperature;
float humidity;

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);   // Heater OFF initially

  dht.begin();
  lcd.init();
  lcd.backlight();
}

void loop() {
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  // Display on LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print(" C");

  lcd.setCursor(0, 1);
  lcd.print("Hum: ");
  lcd.print(humidity);
  lcd.print(" %");

  // Temperature Control
  if (temperature < 37.0) {
    digitalWrite(RELAY_PIN, HIGH); // Heater ON
  } 
  else if (temperature > 38.0) {
    digitalWrite(RELAY_PIN, LOW);  // Heater OFF
  }

  delay(2000);
}
