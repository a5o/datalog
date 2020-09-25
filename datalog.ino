#include <Arduino.h>
#include <Wire.h>
#include "Adafruit_SHT31.h"
#include <SPI.h>
#include <SD.h>

#include "RTClib.h"

const int chipSelect = 10;
File myFile;

Adafruit_SHT31 sht31 = Adafruit_SHT31();

RTC_DS1307 rtc;

void setup() {
  Serial.begin(9600);
  while (!Serial)
    delay(10); 
    
  SD.begin();
  sht31.begin(0x44);
  rtc.begin();
}

void loop() {
  float t = sht31.readTemperature();
  float h = sht31.readHumidity();
  DateTime now = rtc.now();
  if ((! isnan(t)) & (! isnan(h))) {
    Serial.print("*C:"); 
    Serial.print(t); Serial.print(",");
    Serial.print("RH%:"); 
    Serial.println(h);
    myFile = SD.open("data.log", FILE_WRITE);
    myFile.print(now.year(),DEC);
    myFile.print("-");
    myFile.print(now.month(),DEC);
    myFile.print("-");
    myFile.print(now.day(),DEC);
    myFile.print(" ");
    myFile.print(now.hour(), DEC);
    myFile.print(':');
    myFile.print(now.minute(), DEC);
    myFile.print(':');
    myFile.print(now.second(), DEC);
    myFile.print("\t");
    myFile.print(t);
    myFile.print("\t");
    myFile.println(h);
    myFile.close();
  }
  delay(1000);
}
