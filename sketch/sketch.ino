#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN    2
#define DHTTYPE   DHT22
#define RELAY_PIN 3

LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);  // Relay OFF at start (IN low = COM–NO, NC open)
  
  dht.begin();
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("  Humidity Ctrl ");
  delay(2000);
  lcd.clear();
}

void loop() {
  float humid = dht.readHumidity();
  float temp  = dht.readTemperature();

  if (isnan(humid) || isnan(temp)) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!");
    delay(2000);
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Temp:  ");
  lcd.print(temp, 1);
  lcd.print(" C  ");

  lcd.setCursor(0, 1);
  lcd.print("Humid: ");
  lcd.print(humid, 1);
  lcd.print("%  ");

  Serial.print("Temp: ");   Serial.print(temp);   Serial.println(" C");
  Serial.print("Humid: ");  Serial.print(humid);  Serial.println(" %");

  // Humidifier (LED) ON if humidity above 80% — IN high = COM–NC closed
  if (humid > 80) {
    digitalWrite(RELAY_PIN, HIGH);  // COM–NC closed → blue LED on
    lcd.setCursor(15, 1);
    lcd.print("*");
  } else {
    digitalWrite(RELAY_PIN, LOW);   // COM–NO, NC open → blue LED off
    lcd.setCursor(15, 1);
    lcd.print(" ");
  }

  delay(2000);
}