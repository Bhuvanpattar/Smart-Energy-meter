#include <PZEM004T.h>
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// PZEM connected to Arduino pins 10(RX) & 11(TX)
SoftwareSerial pzemSerial(10, 11);
PZEM004T pzem(&pzemSerial);

// LCD 16x2 I2C (Address may be 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smart Energy");
  lcd.setCursor(0, 1);
  lcd.print("Meter Starting...");
  delay(2000);
}

void loop() {

  float voltage = pzem.voltage();
  float current = pzem.current();
  float power   = pzem.power();
  float energy  = pzem.energy();

  lcd.clear();

  // Row 1 : Voltage & Current
  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(voltage);
  lcd.print(" I:");
  lcd.print(current);

  // Row 2 : Power & Energy
  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(power);
  lcd.print(" E:");
  lcd.print(energy);

  // Debug on Serial Monitor
  Serial.print("Voltage: "); Serial.println(voltage);
  Serial.print("Current: "); Serial.println(current);
  Serial.print("Power  : "); Serial.println(power);
  Serial.print("Energy : "); Serial.println(energy);
  Serial.println("-----------------------");

  delay(1000);
}
