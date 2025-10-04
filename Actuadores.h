#ifndef ACTUADORES_H
#define ACTUADORES_H

#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

class actuadores{
  LiquidCrystal_I2C lcd{0x27, 16, 2};
public:
  void lcd_init() {
    lcd.init();
    lcd.backlight();
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("Datalogger UCol");
    lcd.setCursor(0,1); lcd.print("Iniciando...");
  }

  // Muestra fecha/hora o mensaje de buzzer
  void print_lcd(const String& fecha, const String& hora,
                 float temperatura,
                 bool buzzerActivo) {
    lcd.clear();
    lcd.setCursor(0,0);
    // Línea 0: fecha o "Buzzer ACTIVO" si activo
    if (buzzerActivo) lcd.print("Buzzer ACTIVO");
    else              lcd.print(fecha);

    // Línea 1: hora + algún dato corto
    lcd.setCursor(0,1);
    String linea = hora + " T:" + String(temperatura,1);
    if (linea.length() > 16) linea = linea.substring(0,16);
    lcd.print(linea);
  }
};

#endif
