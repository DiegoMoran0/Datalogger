#include <Arduino.h>
#include "My_RTC.h"
#include "Actuadores.h"
#include "jsonFact.h"
#include "MSD.h"
#include "sensores.h"
#include "MQTT.h"
#include "rtos.h"

// ---- Pines / Config ---
#define PIN_DS18B20      33
#define PIN_BUZZER       13
#define PIN_LED_R  25
#define PIN_LED_G  26
#define PIN_LED_B  27

// ---- Objetos globales  ---
Reloj casio;
actuadores act;
json_factory fact;
MicroSD mysd;
sens sen;
MQTT net;
RTOS tsk;

// Estado compartido para el actuador
EstadoActuador estadoBuzzer;

// Variables de lectura del sensor
Lecturas lect;

// ---- Aux fecha/archivo a partir del RTC ----
String fechaArchivo() {
  DateTime now = casio.now(); // acceso directo a DateTime si lo exponemos
  auto fmt2 = [](int v){ return (v<10) ? ("0"+String(v)) : String(v); };
  return String(now.year()) + "_" + fmt2(now.month()) + "_" + fmt2(now.day()) + ".json";
}


void setup() {
  Serial.begin(115200);

  // Inicializaciones hardware
  pinMode(PIN_BUZZER, OUTPUT); digitalWrite(PIN_BUZZER, LOW);
  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_LED_G, OUTPUT);
  pinMode(PIN_LED_B, OUTPUT);

  casio.initClock();              
  act.lcd_init();                 
  sen.senso_init(PIN_DS18B20);        
  mysd.MicroSD_init();            

  // Conexión WiFi y MQTT
  net.setup_WiFi();          // Esto maneja la conexión WiFi
  net.set_MQTT_server();     

  Serial.print("Estado WiFi: ");
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Conectado");
    Serial.print("IP: "); Serial.println(WiFi.localIP());
  } else {
    Serial.println("No se pudo conectar a WiFi");
  }

  // Config RTOS
  tsk.begin(PIN_BUZZER);
}

void loop() {
    // 1️ Actualizar el tiempo de RTOS
    tsk.actualizar_tareas();

    // 2️ Leer sensor cada 5 segundos
    tsk.tarea_sensor(sen, lect);

    // 3️ Actuador (buzzer) según umbral y registrar ON/OFF
    tsk.tarea_actuador(casio, estadoBuzzer, lect);

    // 4️ Actualizar pantalla LCD cada 1 segundo
    tsk.tarea_pantalla(act, casio, lect, estadoBuzzer);

    // 5️ Guardar en SD cada 10 segundos
    tsk.tarea_sd(mysd, fact, casio, lect, estadoBuzzer, fechaArchivo());

    // 6️ Publicar en MQTT cada 5 segundos
    tsk.tarea_mqtt(net, fact, casio, lect, estadoBuzzer);
    net.loop();  // Mantener el cliente MQTT activo

    // 7️ Actualizar LED de estado cada 500 ms
    tsk.tarea_LED(net);
}

