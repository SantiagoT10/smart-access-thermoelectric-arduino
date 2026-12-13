# Sistema de Control de Acceso, Domótica IR y Energía Termoeléctrica (Arduino / C++)

Prototipo de automatización del hogar y eficiencia energética desarrollado en C/C++ sobre plataforma Arduino Uno. Integra control remoto infrarrojo, validación de acceso por radiofrecuencia (RFID), control de actuadores y generación termoeléctrica auxiliar.

## Características principales
- **Control remoto infrarrojo (IR):** Recepción y decodificación de señales de control remoto para encender/apagar iluminación y activar cargas mediante Arduino.
- **Control de acceso inteligente:** Lectura y validación de tarjetas mediante módulo **RFID RC522** para accionar una cerradura automática.
- **Climatización automatizada:** Control de motor/ventilador de corriente directa y monitoreo mediante sensor de temperatura.
- **Alimentación alternativa (Efecto Seebeck):** Integración de una celda Peltier con disipador de aluminio para aprovechar gradientes térmicos como fuente de energía auxiliar.

## Hardware utilizado
- Microcontrolador Arduino Uno
- Receptor infrarrojo (IR) y control remoto
- Módulo lector RFID RC522
- Celda termoeléctrica Peltier + disipador de aluminio
- Sensor de temperatura, optoacoplador MOC3011, cerradura eléctrica, protoboard y motor/ventilador DC

## Evidencia del prototipo

### Etapa de generación termoeléctrica (Celda Peltier y disipador)
![Celda Peltier](celda-peltier.jpg)

### Pruebas de control infrarrojo y circuito en protoboard
![Control IR Arduino](control-ir-arduino.jpg)

### Pruebas de actuador (Ventilador DC)
![Ventilador DC](motor-ventilador.jpg)
