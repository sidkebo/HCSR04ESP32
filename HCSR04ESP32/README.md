# HCSR04ESP32 Library

## Description / Descripción
A precise and efficient library to measure distance using the **HC-SR04** ultrasonic sensor on **ESP32** boards.  
Librería precisa y eficiente para medir distancias con el sensor ultrasónico **HC-SR04** en placas **ESP32**.

This library uses ESP32 native GPIO functions for:
- Accurate timing and pulse handling (manejo preciso de pulsos)
- Timeout protection (protección ante falta de respuesta)
- Reliable distance measurement in centimeters (medición fiable en centímetros)

---

## Installation / Instalación
1. Download or clone this repository into your Arduino libraries folder:  
   `Documents/Arduino/libraries/HCSR04ESP32`
2. Restart Arduino IDE.
3. Open example:  
   **File → Examples → HCSR04ESP32 → HCSR04ESP32_Test**

---

## Usage / Uso

```cpp
#include "HCSR04ESP32.h"

HCSR04ESP32 sensor(5, 18); // TRIG = 5, ECHO = 18

void setup() {
  Serial.begin(115200);
  sensor.begin();
}

void loop() {
  float d = sensor.getDistanceCM(30000); // Timeout: 30 ms
  if (d >= 0) {
    Serial.print("Distance: ");
    Serial.print(d);
    Serial.println(" cm");
  } else {
    Serial.println("Out of range / Fuera de rango");
  }
  delay(500);
}

```

## Online Simulation / Simulación en línea

You can try the **HCSR04ESP32** library in a Wokwi simulation:  

https://wokwi.com/projects/442729917279586305


## Pinout Example / Ejemplo de conexión

Sensor Pin  | ESP32 GPIO | Description / Descripción
------------|------------|------------------------------------
     VCC    |     5V     |   Power / Alimentación
     GND    |    GND     |   Ground / Tierra
     TRIG   |   GPIO 5   |Trigger signal / Señal de disparo
     ECHO   |   GPIO 18  |  Echo signal / Señal de eco


## License / Licencia

This project is released under the MIT License.  
Developed by **Eduardo Balderrama - sidkebo**  

Este proyecto se publica bajo la licencia MIT.  
Desarrollado por **Eduardo Balderrama - sidkebo**
