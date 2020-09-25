#include <Arduino.h>
#include <Wire.h>
#include "Adafruit_SHT31.h"
#include <SPI.h>
#include <SD.h>
#include <avr/sleep.h>
#include <avr/wdt.h>
#include "RTClib.h"

const int chipSelect = 10;
File myFile;

Adafruit_SHT31 sht31 = Adafruit_SHT31();

RTC_DS1307 rtc;

// watchdog interrupt
ISR (WDT_vect) 
{
   wdt_disable();  // disable watchdog
}  // end of WDT_vect

void watchdogEnable() {
      // disable ADC
    ADCSRA = 0;  

    // clear various "reset" flags
    MCUSR = 0;     
    // allow changes, disable reset
    WDTCSR = bit (WDCE) | bit (WDE);
    // set interrupt mode and an interval 
    WDTCSR = bit (WDIE) | bit (WDP3) | bit (WDP0);    // set WDIE, and 8 seconds delay
    wdt_reset();  // pat the dog
  
    set_sleep_mode (SLEEP_MODE_PWR_DOWN);  
    sleep_enable();

    noInterrupts ();           // timed sequence follows

    // will be called when pin D2 goes low  
    //attachInterrupt (0, wakeUp, FALLING);
    //attachInterrupt (1, wakeUpConf, FALLING);
    
    EIFR = bit (INTF0);  // clear flag for interrupt 0
    EIFR = bit (INTF1);  // clear flag for interrupt 1
    
    // turn off brown-out enable in software
    MCUCR = bit (BODS) | bit (BODSE);
    MCUCR = bit (BODS); 
    interrupts ();             // guarantees next instruction executed
    sleep_cpu ();  
  
    // cancel sleep as a precaution
    sleep_disable();    

}

void setup() {
  Serial.begin(9600);
  while (!Serial)
    delay(10);  
  
  SD.begin();
  //sht31.begin(0x44);
  //rtc.begin();
  TWCR &= ~(bit(TWEN) | bit(TWIE) | bit(TWEA));
}

void loop() {
  Wire.begin();
  sht31.begin(0x44);
  rtc.begin();
  float t = sht31.readTemperature();
  float h = sht31.readHumidity();
  DateTime now = rtc.now();
  if ((! isnan(t)) & (! isnan(h))) {
    Serial.print("*C:"); 
    Serial.print(t); Serial.print(",");
    Serial.print("RH%:"); 
    Serial.println(h);
    Serial.flush();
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
  
  // turn off I2C
  TWCR &= ~(bit(TWEN) | bit(TWIE) | bit(TWEA));

  // turn off I2C pull-ups
  //digitalWrite (A4, LOW);
  //digitalWrite (A5, LOW);
  
  watchdogEnable();
}
