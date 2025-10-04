#ifndef MY_RTC_H
#define MY_RTC_H

#include <Arduino.h>
#include "RTClib.h"

class Reloj {
  RTC_DS1307 rtc;
  String fmt2(int v){ return (v<10) ? ("0"+String(v)) : String(v); }
public:
  void initClock() {
    if (!rtc.begin()) {
      Serial.println("No se encontró el RTC");
    }
    if (!rtc.isrunning()) {
      // Ajustar al momento de compilación si está parado
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
  }

  // Devuelve "DD-MM-YYYY"
  String showDate(char) {
    DateTime now = rtc.now();
    return fmt2(now.day()) + "-" + fmt2(now.month()) + "-" + String(now.year());
  }

  // Devuelve "HH:MM:SS"
  String showTime() {
    DateTime now = rtc.now();
    return fmt2(now.hour()) + ":" + fmt2(now.minute()) + ":" + fmt2(now.second());
  }

  // Útil para archivo
  DateTime now() { return rtc.now(); }
};

#endif
