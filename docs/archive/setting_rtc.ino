#include <Wire.h>
#include "RTClib.h"

RTC_DS3231 rtc;

void setup () {
  Serial.begin(115200);
  Wire.begin(22, 21);
  rtc.begin();

  // Set waktu ke saat ini (hanya perlu sekali)
  rtc.adjust(DateTime(2025, 6, 11, 23, 53, 20));  // YYYY, MM, DD, HH, MM, SS
}

void loop() {
  DateTime now = rtc.now();

  Serial.print(now.hour());
  Serial.print(":");
  Serial.print(now.minute());
  Serial.print(":");
  Serial.println(now.second());

  delay(1000);
}