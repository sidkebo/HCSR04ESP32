#pragma once
#include "Arduino.h"

#include "esp32-hal-gpio.h"
#include "esp32-hal.h"

class HCSR04ESP32 {
  public:
    HCSR04ESP32(int trigPin, int echoPin);

    void begin();
    float getDistanceCM(unsigned long timeout = 30000); // Devuelve distancia en cm
    unsigned long getPulseDuration(unsigned long timeout = 30000); // Solo devuelve duración del pulso en us

  private:
    int _trigPin;
    int _echoPin;

};


