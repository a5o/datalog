#include <Arduino.h>
#include <Wire.h>
#include "Adafruit_SHT31.h"
#include <SPI.h>
#include <SD.h>

const int chipSelect = 10;
File myFile;

Adafruit_SHT31 sht31 = Adafruit_SHT31();
bool enableHeater = false;

void setup() {
  Serial.begin(9600);
  while (!Serial)
    delay(10); 
    
  SD.begin();
  sht31.begin(0x44);
}

void loop() {
  float t = sht31.readTemperature();
  float h = sht31.readHumidity();
  if ((! isnan(t)) & (! isnan(h))) {
    Serial.print("*C:"); 
    Serial.print(t); Serial.print(",");
    Serial.print("RH%:"); 
    Serial.println(h);
    myFile = SD.open("data.log", FILE_WRITE);
    myFile.print(t);
    myFile.print("\t");
    myFile.println(h);
    myFile.close();
  }
  delay(1000);
}
