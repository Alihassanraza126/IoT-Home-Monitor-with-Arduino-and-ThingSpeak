# IoT Home Monitor with Arduino and ThingSpeak

This project is a smart home monitoring system built with an Arduino and an ESP8266 Wi-Fi module. It continuously measures the surrounding environment's conditions and logs the data to a ThingSpeak dashboard for remote viewing.

<p align="center">
  <img src="circuit%20diagram.png" alt="Circuit Diagram" width="800">
</p>

## 🎥 Video Demonstration
[Watch the Project Video on YouTube](YOUR_YOUTUBE_LINK_HERE) *(Replace with your actual link if you have one)*

## 🛠 Hardware Components
* Arduino Uno / Nano
* ESP8266 Wi-Fi Module (Connected via Serial RX/TX)
* DHT11 Temperature & Humidity Sensor
* Gas Sensor (Analog Read)
* LDR / Photoresistor (Analog Read)
* 16x2 LCD Display

## ⚙️ Features
1. **Local Display:** Values for Humidity, Temperature, Gas, and Light levels are displayed locally on the LCD screen.
2. **Cloud Logging:** The Arduino uses AT commands to communicate with the ESP8266 to send HTTP GET requests to the ThingSpeak API.
3. **Sensor Updates:** Refreshes values continuously and pushes updates to ThingSpeak fields (Field 1: Temp, Field 2: Humidity, Field 3: Gas, Field 4: Light).

## 🚀 How to Use
1. Open `complete_code_thingspeak.ino` in the Arduino IDE.
2. Update the Wi-Fi credentials:
   ```cpp
   String agAdi = "YOUR_WIFI_NAME";
   String agSifresi = "YOUR_WIFI_PASSWORD";
   ```
3. Update the ThingSpeak API Key:
   ```cpp
   String veri = "GET https://api.thingspeak.com/update?api_key=YOUR_API_KEY"; 
   ```
4. Wire the components according to the circuit diagram shown above.
5. Compile and upload to the Arduino.
