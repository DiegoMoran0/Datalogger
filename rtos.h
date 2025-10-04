#ifndef RTOS_H
#define RTOS_H

#include <Arduino.h>
#include "jsonFact.h"
#include "My_RTC.h"
#include "Actuadores.h"
#include "MSD.h"
#include "sensores.h"
#include "MQTT.h"

#define T_MS_SENSOR   5000
#define T_MS_PANT     1000
#define T_MS_SD      10000
#define T_MS_MQTT     5000
#define T_MS_LED       500

#define MQTT_TOPIC   "20195941_Diego"

class RTOS {
  // timers
  uint32_t t_now = 0;
  uint32_t t_sensor_prev = 0;
  uint32_t t_pant_prev   = 0;
  uint32_t t_sd_prev     = 0;
  uint32_t t_mqtt_prev   = 0;
  uint32_t t_led_prev    = 0;

  // Pines para los LEDs RGB
  int pin_buzzer = -1;
  int pin_led_wifi = -1;
  int pin_led_mqtt = -1;
  int pin_led_r = 25; 
  int pin_led_g = 26; 
  int pin_led_b = 27; 

  // lógica actuador 
  const float UMBRAL_TEMP = 28.0;

  // helpers
  String fecha(Reloj& clk){ return clk.showDate('-'); }
  String hora (Reloj& clk){ return clk.showTime(); }

public:
  void begin(int pinBuzzer) {
    pin_buzzer = pinBuzzer;
    pinMode(pin_led_r, OUTPUT); 
    pinMode(pin_led_g, OUTPUT);
    pinMode(pin_led_b, OUTPUT);
  }

  void actualizar_tareas() { t_now = millis(); }

  // i) Sensor
  void tarea_sensor(sens& s, Lecturas& lect) {
    if (t_now - t_sensor_prev >= T_MS_SENSOR) {
      t_sensor_prev = t_now;
      s.getValuedht(lect);
      Serial.print("[SENSOR] T="); Serial.print(lect.temp);
    }
  }

  // ii + vi) Actuador (buzzer) según lectura y registrar horas
  void tarea_actuador(Reloj& clk, EstadoActuador& act, const Lecturas& lect) {
    bool activar = (!isnan(lect.temp) && lect.temp >= UMBRAL_TEMP);
    if (activar && !act.activo) {
      act.activo = true;
      act.ultimoOn = hora(clk) + " " + fecha(clk);
      if (pin_buzzer >= 0) digitalWrite(pin_buzzer, HIGH);
      Serial.println("[ACT] Buzzer ON");
    } else if (!activar && act.activo) {
      act.activo = false;
      act.ultimoOff = hora(clk) + " " + fecha(clk);
      if (pin_buzzer >= 0) digitalWrite(pin_buzzer, LOW);
      Serial.println("[ACT] Buzzer OFF");
    }
  }

  // iii) Pantalla
  void tarea_pantalla(actuadores& a, Reloj& clk, const Lecturas& lect, const EstadoActuador& act) {
    if (t_now - t_pant_prev >= T_MS_PANT) {
      t_pant_prev = t_now;
      a.print_lcd(fecha(clk), hora(clk), lect.temp, act.activo);
    }
  }

  // iv) SD
  void tarea_sd(MicroSD& sd, json_factory& jf, Reloj& clk, const Lecturas& lect,
                const EstadoActuador& act, const String& filename) {
    if (t_now - t_sd_prev >= T_MS_SD) {
      t_sd_prev = t_now;
      String js = jf.make_json(fecha(clk), hora(clk), lect, act);
      sd.SaveFile(filename, js);
    }
  }


// v) MQTT con JSON completo
void tarea_mqtt(MQTT& mq, json_factory& jf, Reloj& clk, const Lecturas& lect,
                const EstadoActuador& act) {
    if (t_now - t_mqtt_prev >= T_MS_MQTT) {
        t_mqtt_prev = t_now;

        // Intentar reconectar si no estamos conectados
        if (!mq.mqtt_ok()) {
            mq.reconnect_MQTT();
        }

        // Si ya estamos conectados, enviamos el JSON
        if (mq.mqtt_ok()) {
            String payload = jf.make_json(fecha(clk), hora(clk), lect, act);
            mq.publish(MQTT_TOPIC, payload.c_str());
            Serial.print("[MQTT] TX -> ");
            Serial.println(payload);
        }
    }
}


  // vii) LED estados
  void tarea_LED(MQTT& mq) {
    if (t_now - t_led_prev >= T_MS_LED) {
      t_led_prev = t_now;
      bool wifiConnected = (WiFi.status() == WL_CONNECTED);  // Verificar WiFi
      mostrarEstadoRGB(wifiConnected, mq.mqtt_ok());
    }
  }

  // Definición de la función de color RGB dentro de la clase RTOS
  void mostrarEstadoRGB(bool wifiOK, bool mqttOK) {
    if (!wifiOK) {
      digitalWrite(pin_led_r, LOW);
      digitalWrite(pin_led_g, HIGH);
      digitalWrite(pin_led_b, HIGH);
    } else if (wifiOK && !mqttOK) {
      digitalWrite(pin_led_r, HIGH);
      digitalWrite(pin_led_g, HIGH);
      digitalWrite(pin_led_b, LOW);
    } else {
      digitalWrite(pin_led_r, HIGH);
      digitalWrite(pin_led_g, LOW);
      digitalWrite(pin_led_b, HIGH);
    }
  }
};

#endif
