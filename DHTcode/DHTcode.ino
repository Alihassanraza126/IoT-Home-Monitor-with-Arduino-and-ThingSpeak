#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include "DHT.h"
#define DHTPIN 2     // Digital pin connected to the DHT sensor
#define DHTTYPE DHT11   // DHT 11
#define gassensor A0 
#define LDR A1 
int red=3;
int green=4;
int gaslevel=0;
int light=0;

//#define DHTTYPE DHT22   // DHT 22  (AM2302), AM2321
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  lcd.begin();

  // Turn on the blacklight and print a message.
  lcd.backlight();
  lcd.print("Home Monitor");
  Serial.println(F("DHTxx test!"));
  pinMode(gassensor,INPUT);
  pinMode(LDR,INPUT);
  pinMode(red,OUTPUT);
  pinMode(green,OUTPUT);
  dht.begin();
}

void loop() {
  // Wait a few seconds between measurements.
  delay(2000);
 gaslevel = analogRead(gassensor);
 light= analogRead(LDR);


  // Reading temperature or humidity takes about 250 milliseconds!
  // Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)
  float h = dht.readHumidity();
  int H=h;
  // Read temperature as Celsius (the default)
  float t = dht.readTemperature();
  int T=t;
  // Read temperature as Fahrenheit (isFahrenheit = true)
  float f = dht.readTemperature(true);
  int F=f;
  // Check if any reads failed and exit early (to try again).
  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }
  if (gaslevel>400)
  {
    digitalWrite(red,HIGH);
    digitalWrite(green,LOW);
    }
  else
  {
    digitalWrite(red,LOW);
    digitalWrite(green,HIGH);
    }

  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F("%  Temperature: "));
  Serial.print(t);
  Serial.print(F("°C "));
  Serial.print(f);
  Serial.println(F("°F "));
  Serial.print("gaslevel=");
  Serial.print(gaslevel);
  Serial.print("   LDR=");
  Serial.println(light);

  lcd.setCursor(0,0);
  lcd.print("Gas:");
  lcd.print(gaslevel);
  lcd.print("  LDR:");
  lcd.print(light);
  lcd.print("  ");
  
  lcd.setCursor(0,1);
  lcd.print("H:");
  lcd.print(H);
  lcd.print("%");
  lcd.print(" T:");
  lcd.print(T);
  lcd.print("C ");
  lcd.print(F);
  lcd.print("F");
  lcd.print("  ");




  

}
