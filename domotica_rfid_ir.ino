/*
 * Proyecto: Sistema de Control de Acceso, Domotica IR y Climatizacion Automatizada
 * Lenguaje: C++ (Arquitectura Orientada a Objetos sobre Arduino Uno)
 * Autor: Santiago Tapia Rivera (SantiagoT10)
 */

#include <SPI.h>
#include <MFRC522.h>
#include <IRremote.h>

// Configuracion de pines y constantes del sistema
namespace Config {
    constexpr uint8_t SS_PIN = 10;
    constexpr uint8_t RST_PIN = 9;
    constexpr uint8_t PIN_IR = 2;
    constexpr uint8_t PIN_TEMP = A0;
    constexpr uint8_t PIN_CERRADURA = 4;
    constexpr uint8_t PIN_VENTILADOR = 5;
    constexpr uint8_t PIN_LED_ACCESO = 6;
    constexpr uint8_t PIN_LED_LUZ = 7;

    constexpr float TEMP_UMBRAL = 28.0f;
    constexpr unsigned long CODIGO_IR_LUZ = 0xFF30CF;
    constexpr unsigned long CODIGO_IR_VENTILADOR = 0xFF18E7;
    constexpr byte UID_AUTORIZADO[4] = {0xDE, 0xAD, 0xBE, 0xEF};
}

// Clase principal que encapsula la logica domotica
class SistemaDomotico {
private:
    MFRC522 rfid;
    IRrecv irrecv;
    decode_results resultadosIR;
    bool estadoLuz;
    bool ventiladorManual;

    void parpadearAlerta(uint8_t repeticiones) {
        for (uint8_t i = 0; i < repeticiones; ++i) {
            digitalWrite(Config::PIN_LED_ACCESO, HIGH);
            delay(150);
            digitalWrite(Config::PIN_LED_ACCESO, LOW);
            delay(150);
        }
    }

public:
    // Constructor con lista de inicializacion
    SistemaDomotico() 
        : rfid(Config::SS_PIN, Config::RST_PIN), 
          irrecv(Config::PIN_IR), 
          estadoLuz(false), 
          ventiladorManual(false) {}

    void iniciar() {
        Serial.begin(9600);
        SPI.begin();
        rfid.PCD_Init();
        irrecv.enableIRIn();

        pinMode(Config::PIN_CERRADURA, OUTPUT);
        pinMode(Config::PIN_VENTILADOR, OUTPUT);
        pinMode(Config::PIN_LED_ACCESO, OUTPUT);
        pinMode(Config::PIN_LED_LUZ, OUTPUT);

        digitalWrite(Config::PIN_CERRADURA, LOW);
        digitalWrite(Config::PIN_VENTILADOR, LOW);
        digitalWrite(Config::PIN_LED_ACCESO, LOW);
        digitalWrite(Config::PIN_LED_LUZ, LOW);

        Serial.println(F("[OK] Sistema Domotico C++ Iniciado"));
    }

    void procesarRFID() {
        if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
            return;
        }

        bool accesoPermitido = true;
        for (byte i = 0; i < rfid.uid.size; ++i) {
            if (i < 4 && rfid.uid.uidByte[i] != Config::UID_AUTORIZADO[i]) {
                accesoPermitido = false;
            }
        }

        if (accesoPermitido) {
            Serial.println(F("[ACCESO] Tarjeta valida. Abriendo cerradura..."));
            digitalWrite(Config::PIN_LED_ACCESO, HIGH);
            digitalWrite(Config::PIN_CERRADURA, HIGH);
            delay(3000);
            digitalWrite(Config::PIN_CERRADURA, LOW);
            digitalWrite(Config::PIN_LED_ACCESO, LOW);
        } else {
            Serial.println(F("[ALERTA] Tarjeta no autorizada."));
            parpadearAlerta(3);
        }

        rfid.PICC_HaltA();
        rfid.PCD_StopCrypto1();
    }

    void procesarIR() {
        if (irrecv.decode(&resultadosIR)) {
            if (resultadosIR.value == Config::CODIGO_IR_LUZ) {
                estadoLuz = !estadoLuz;
                digitalWrite(Config::PIN_LED_LUZ, estadoLuz ? HIGH : LOW);
                Serial.println(estadoLuz ? F("[IR] Luz ENCENDIDA") : F("[IR] Luz APAGADA"));
            } else if (resultadosIR.value == Config::CODIGO_IR_VENTILADOR) {
                ventiladorManual = !ventiladorManual;
                Serial.println(ventiladorManual ? F("[IR] Ventilador MANUAL") : F("[IR] Ventilador AUTO"));
            }
            irrecv.resume();
        }
    }

    void controlarClima() {
        int lectura = analogRead(Config::PIN_TEMP);
        float temperaturaC = (lectura * (5.0f / 1023.0f)) * 100.0f;

        bool activar = ventiladorManual || (temperaturaC >= Config::TEMP_UMBRAL);
        digitalWrite(Config::PIN_VENTILADOR, activar ? HIGH : LOW);
    }
};

// Instancia global del sistema
SistemaDomotico casaInteligente;

void setup() {
    casaInteligente.iniciar();
}

void loop() {
    casaInteligente.procesarRFID();
    casaInteligente.procesarIR();
    casaInteligente.controlarClima();
    delay(100);
}
