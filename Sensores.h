#ifndef SENSORES_H
#define SENSORES_H

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "jsonFact.h" 

class sens {
  OneWire* oneWire;
  DallasTemperature* sensors;
  uint8_t pin;

public:
  void senso_init(uint8_t pin_ds18b20) {
    pin = pin_ds18b20;
    oneWire = new OneWire(pin);
    sensors = new DallasTemperature(oneWire);
    sensors->begin();
  }

  void getValuedht(Lecturas& out) {
    sensors->requestTemperatures();              // solicitar temperatura
    float tempC = sensors->getTempCByIndex(0);  
    out.temp = tempC;
  }
};

#endif
