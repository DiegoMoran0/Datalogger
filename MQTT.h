#ifndef MQTT_WRAPPER_H
#define MQTT_WRAPPER_H

#include <WiFi.h>
#include <PubSubClient.h>  

// Ajusta tu hotspot 
#define HOTSPOT_WIFI  "RED1"
#define HOTSPOT_PWD   "Telmex1234"
#define MQTT_SERVER   "test.mosquitto.org"
#define MQTT_PORT     1883

class MQTT {
  WiFiClient wifi;
  PubSubClient client;  

public:
  MQTT() : client(wifi) {}  
  
  // Configurar la red WiFi
  void setup_WiFi () {
  WiFi.mode(WIFI_STA);
  WiFi.begin(HOTSPOT_WIFI, HOTSPOT_PWD);
  Serial.print("Conectando a WiFi: "); Serial.println(HOTSPOT_WIFI);

  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis()-t0 < 30000) {  // 30 segundos
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi conectado!");
    Serial.print("IP: "); Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nNo se pudo conectar a WiFi");
  }
}


  // Establecer el servidor MQTT
  void set_MQTT_server () {
    client.setServer(MQTT_SERVER, MQTT_PORT);
  }

  // Función de reconexión MQTT
  void reconnect_MQTT () {
    if (!client.connected()) {
      while (!client.connected()) {
        Serial.print("Conectando a MQTT...");
        if (client.connect("ESP32_Datalogger")) {
          Serial.println("Conectado");
          client.subscribe("test_topic");
        } else {
          Serial.print("Falló con el código de error ");
          Serial.println(client.state());
          delay(5000);
        }
      }
    }
  }

  // Publicar mensaje en un topic
  void publish(const String& topic, const char* payload) {
    client.publish(topic.c_str(), payload);
  }

  // Mantener el cliente MQTT activo
  void loop() {
    client.loop();
  }

  // Comprobar conexión de MQTT
  bool mqtt_ok() {
    return client.connected();
  }
};

#endif
