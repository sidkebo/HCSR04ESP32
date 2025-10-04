#include "HCSR04ESP32.h"

HCSR04ESP32::HCSR04ESP32(int trigPin, int echoPin) {
  _trigPin = trigPin;
  _echoPin = echoPin;
}

void HCSR04ESP32::begin() {
  // Configurar TRIG como salida
  pinMode(_trigPin, OUTPUT);
  gpio_pulldown_dis((gpio_num_t)_trigPin);
  gpio_pullup_dis((gpio_num_t)_trigPin);

  // Configurar ECHO como entrada
  pinMode(_echoPin, INPUT);
  gpio_pulldown_en((gpio_num_t)_echoPin);
}

unsigned long HCSR04ESP32::getPulseDuration(unsigned long timeout) {
  // Generar pulso de 10us en TRIG
  gpio_set_level((gpio_num_t)_trigPin, 0);
  ets_delay_us(2);
  gpio_set_level((gpio_num_t)_trigPin, 1);
  ets_delay_us(10);
  gpio_set_level((gpio_num_t)_trigPin, 0);

  // Esperar inicio del pulso en ECHO
  unsigned long start = micros();
  while (gpio_get_level((gpio_num_t)_echoPin) == 0) {
    if (micros() - start > timeout) return 0; // timeout
  }

  unsigned long pulseStart = micros();
  while (gpio_get_level((gpio_num_t)_echoPin) == 1) {
    if (micros() - pulseStart > timeout) return 0; // timeout
  }

  unsigned long pulseEnd = micros();
  return pulseEnd - pulseStart;
}

float HCSR04ESP32::getDistanceCM(unsigned long timeout) {
  unsigned long duration = getPulseDuration(timeout);
  if (duration == 0) return -1; // Sin respuesta
  return (duration * 0.0343f) / 2.0f; // cm
}
