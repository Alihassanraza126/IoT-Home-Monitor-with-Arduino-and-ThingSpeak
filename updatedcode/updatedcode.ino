//////////////////////////////Include Libraries////////////////////////////////////////////
#include <dht11.h>                    //Initialize DHT11 Library
#include <SPI.h>                      // Include SPI library (needed for the SD card)
#include <SD.h>                       // Include SD library
#include <SoftwareSerial.h>           // Include to communicate with the serial commands
#include <Wire.h>                     // Library allows you to communicate with I2C / TWI devices
#include <LiquidCrystal.h>            // Include the LCD1602 or 1604 
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);  // Define pins for LCD        

////////////////////////////// Define Pins ////////////////////////////////////////////                       
#define gassensor A0                  // Define Gas sensor pin as A0
#define LDR A1                        // Define LDR sensor pin as A1
#define dht11Pin  A2                  // Define sht11 sensor pin as A2
int rxPin = 10;                        // ESP8266 RX pin 8
int txPin = 11;                        // ESP8266 TX pin 9

////////////////////////////// Set Network////////////////////////////////////////////
String agAdi = "PTCL-BB";       // write the name of our network here.    
String agSifresi = "77665544";       // write the password of our network here.

//////////////////////////////Initialize Variables////////////////////////////////////////////
int gas=0;                            // Initialize variable gas to store Gas sensor readings
int ldr=0;                            // Initialize variable ldr to store ldr sensor readings
float sicaklik, nem;                  // Initialize variables to store temperature and humidity sensor readings

//////////////////////////////Some Important Commands////////////////////////////////////////////
File dataFile;                        // For acessing SD card writing and readung commands
String ip = "184.106.153.149";        // Thingspeak ip adresi
dht11 DHT11;                          // Getting ready the sensor
SoftwareSerial esp(rxPin, txPin);     // We make serial communication pin settings.

void setup() {  
  lcd.begin(16, 2);                           // Set the LCD we are using 
  Serial.begin(9600);                         // We are starting our communication with the serial port.
  esp.begin(115200);   
  //while (!Serial)
   // ;                                         // wait for serial port to connect. Needed for native USB port only
  Serial.print("Initializing SD card...");    // SerialPrint Command
  if (!SD.begin()) {
    Serial.println("initialization failed!"); // SerialPrint Command with new line
   // while (1);
  }
  Serial.println("initialization done.");     // SerialPrint Command
  
  Serial.println("Started");                  // SerialPrint Command
  lcd.clear();                                // Clear the LCD
  lcd.setCursor(0, 0);                        // Move cursor to zero column zero row
  lcd.print("Home Monitor");                  // print on LCD
  pinMode(gassensor,INPUT);                   // Set the gassensor as INPUT
  pinMode(LDR,INPUT);                         // Set the gassensor as INPUT
                                              // We are starting serial communication with ESP8266. 
  esp.println("AT");                          // We do the module control with the AT command.
  Serial.println("AT  sent ");
  while(!esp.find("OK")){                     // We wait until the module is ready.
    esp.println("AT");
    Serial.println("ESP8266 Not Find.");
  }
  Serial.println("OK Command Received");
  esp.println("AT+CWMODE=1");                 // We set the ESP8266 module as a client.
  while(!esp.find("OK")){                     // We wait until the setting is done.
    esp.println("AT+CWMODE=1");
    Serial.println("Setting is ....");
  }
  Serial.println("Set as client");
  Serial.println("Connecting to the Network ...");
  esp.println("AT+CWJAP=\""+agAdi+"\",\""+agSifresi+"\"");    // We are connecting to our network.
  while(!esp.find("OK"));                                     // We wait until it is connected to the network.
  Serial.println("connected to the network.");
  delay(1000);
}

uint16_t line = 1;

void loop() {
  esp.println("AT+CIPSTART=\"TCP\",\""+ip+"\",80"); // We connect to Thingspeak.
  if(esp.find("Error")){                            // We check the connection error.
    Serial.println("AT+CIPSTART Error");            // Print commmand          
  }
  DHT11.read(dht11Pin);                             // Initialize the dhtsensor
  sicaklik = (float)DHT11.temperature;              // Read temperature using DHT11 
  nem = (float)DHT11.humidity;                      // Read humidity using DHT11 
  gas = analogRead(gassensor);                      // Read gassensor data
  ldr= analogRead(LDR);                             // Read ldrsensor data
  
  callESP();                                        // Call ESP1
  
  printLCD();                                       // Call LCD

  callsdcard();                                     // Call sdcard

  

}
void callESP()
{
  String veri = "GET https://api.thingspeak.com/update?api_key=FX7JQD5G22TM5S2N";   // Thingspeak command. We write our own api key in the key part.                                   
  veri += "&field1=";                                                               // Set field 1
  veri += String(sicaklik);                                                         // The temperature variable we will send
  veri += "&field2=";                                                               // Set field 2
  veri += String(nem);                                                              // The moisture variable we will send
  veri += "&field3=";                                                               // Set field 3
  veri += String(gas);                                                              // The gas variable we will send
  veri += "&field4=";                                                               // Set field 4
  veri += String(ldr);                                                              // The ldr variable we will send
  veri += "\r\n\r\n\r\n\r\n";                                                       // Format of data sending
  esp.print("AT+CIPSEND=");                                                         // We give the length of data that we will send to ESP.
  esp.println(veri.length()+2);
  delay(2000);
  if(esp.find(">")){                                                                // The commands in it are running when ESP8266 is ready..
    esp.print(veri);                                                                // We send the data.
    Serial.println(veri);
    Serial.println("Data sent.");
    delay(1000);
  }
  Serial.println("Connection Closed.");
  esp.println("AT+CIPCLOSE");                                                       // we close the link
  delay(1000); // We wait 1 second for sending new data.
  }

void printLCD()
{
  lcd.setCursor(0,0);  // Move cursor to 1 column and 1 row
  lcd.print("Gas:");   // Print on LCD "Gas"
  lcd.print(gas);      // Print on LCD gas variable value
  lcd.print("  LDR:"); // Print on LCD LDR
  lcd.print(ldr);      // Print on LCD ldr variable value
  lcd.print("  ");     // Print on LCD blank spaces
  
  lcd.setCursor(0,1);  // Move cursor to 1 colum 2 row
  lcd.print("Humid:"); // Print on LCD Humid
  lcd.print(nem);      // Print on LCD nem variable value
  lcd.print("%");      // Print on LCD %
  lcd.print(" Temp:"); // Print on LCD temp:
  lcd.print(sicaklik); // Print on LCD sicaklik variable value
  lcd.print("C ");     // Print on LCD C
  lcd.print("  ");     // Print on LCD blank spaces
  }

void callsdcard()
{
  dataFile = SD.open("Sensordata.txt", FILE_WRITE); // Open SD card and make a file named as sensordata  
                                                    // if the file opened okay, write to it:
  if (dataFile) {
                                                    // Write data to SD card file (Sensordata.txt)
    dataFile.print(line++);                         // Print line no.
    dataFile.print(":    Temperature = ");          
    dataFile.print(sicaklik);
    dataFile.print("°C,    Humidity = ");
    dataFile.print(nem);
    dataFile.print("%  Gas= ");
    dataFile.print(gas);
    dataFile.print("  LDR= ");
    dataFile.println(ldr);
    dataFile.close();
    
  }
  // if the file didn't open, print an error:
  else
    Serial.println("error opening Sensordata.txt");
  }
