#ifndef JSONFACT_H
#define JSONFACT_H

#include <Arduino.h>
#include <ArduinoJson.h>

// Estructuras de apoyo (también se usan en RTOS/sensores)
struct EstadoActuador {
  bool activo = false;
  String ultimoOn = "";   // "HH:MM:SS DD-MM-YYYY"
  String ultimoOff = "";
};
struct Lecturas {
  float temp = NAN;
  float hum  = NAN;
};

class json_factory{
public:
  // Mensaje JSON principal (para SD y MQTT)
  String make_json(const String& fecha, const String& hora,
                   const Lecturas& lect, const EstadoActuador& act) {
    StaticJsonDocument<512> doc;
    doc["Fecha"] = fecha;            // DD-MM-YYYY
    doc["Hora"]  = hora;             // HH:MM:SS
    doc["Sensor"]["temperatura"] = lect.temp;

    JsonObject a = doc.createNestedObject("Actuador");
    a["buzzer_activo"] = act.activo;
    a["ultimo_on"]  = act.ultimoOn;

    String out; serializeJson(doc, out);
    return out;
  }
};

#endif
