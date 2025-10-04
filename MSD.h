#ifndef MicroSD_h
#define MicroSD_h

#include <Arduino.h>
#include <SD.h>
#include <SPI.h>

#define MICROSD_PIN 5

class MicroSD  {
  bool ready = false;
public:
  void MicroSD_init (){
    // Intentar inicializar y si falla, trabajaremos con Serial como respaldo
    ready = SD.begin(MICROSD_PIN);
    if (ready) Serial.println(F("MicroSD inicializada"));
    else       Serial.println(F("Fallo MicroSD: se usará Serial como respaldo"));
  }

  // Guarda una línea JSON en /<archivo>
  void SaveFile ( const String& filename, const String& jsonLine ){
    if (!ready) {
      Serial.print("[SD->Serial] "); Serial.print(filename); Serial.print(": ");
      Serial.println(jsonLine);
      return;
    }
    File f = SD.open("/" + filename, FILE_APPEND);
    if (f) {
      f.println(jsonLine);
      f.close();
    } else {
      Serial.print("Error abriendo "); Serial.println("/"+filename);
    }
  }

  // Lee archivo y lo vuelca a Serial (opcional para depurar)
  void ReadFile ( const String& filename ) {
    if (!ready) {
      Serial.print("[SD NO DISPONIBLE] "); Serial.println(filename);
      return;
    }
    File f = SD.open("/" + filename);
    if (f) {
      while (f.available()) Serial.write(f.read());
      f.close();
    } else {
      Serial.print("No se pudo abrir "); Serial.println("/"+filename);
    }
  }
};

#endif
