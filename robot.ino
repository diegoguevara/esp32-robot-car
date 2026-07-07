/*
 * Carro Robot por Bluetooth
 * Proyecto: ROBOT por MaLu Guevara
 *
 * Un robot de 2 ruedas que se maneja desde un telefono Android por Bluetooth
 * Clasico (SPP), usando una app gratuita para carritos RC como
 * "Bluetooth Electronics" (Keuwlsoft). 
 * (https://play.google.com/store/apps/details?id=com.giristudio.hc05.bluetooth.arduino.control)
 *
 * La app envia un solo caracter por accion, y envia 'S' (stop/detener) cuando
 * se suelta el boton:
 *     F = adelante   B = atras   L = izquierda   R = derecha   S = detener
 *
 * Hardware:
 * - Placa ESP32 (trae Bluetooth Clasico integrado) - alimentada con pila de 9V
 * - Driver de motores L298N (doble puente H)
 * - 2 motores TT con caja reductora; el porta-pilas de 4xAA alimenta SOLO los
 *   motores.
 *
 * Velocidad del motor: FIJA al maximo. Los puentes ENA y ENB del L298N se dejan
 * puestos (conectados a 5V), asi que este programa solo controla los pines de
 * direccion IN1-IN4. (Para agregar velocidad ajustable mas adelante: quitar los
 * jumpers ENA/ENB, conectarlos a pines PWM y usar analogWrite en esos pines.)
 *
 * IMPORTANTE: el GND del ESP32 y el GND del L298N deben compartir una tierra
 * comun, aunque el ESP32 (pila de 9V) y los motores (4xAA) usen fuentes de
 * alimentacion distintas.
 *
 * Configuracion: instalar el soporte de placas "esp32 by Espressif" (la version
 * 3.x sirve) en el IDE de Arduino. Placa: "ESP32 Dev Module". No se necesita
 * ninguna libreria externa -- BluetoothSerial viene incluida con el core del ESP32.
 */

// ========================================
// LIBRERIAS
// ========================================
#include "BluetoothSerial.h"   // Bluetooth Clasico (SPP), parte del core del ESP32

// Falla de inmediato con un mensaje claro si esta placa no tiene Bluetooth
// Clasico (por ejemplo un ESP32-S3/C3). Un ESP32 normal si lo tiene.
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error "El Bluetooth Clasico no esta habilitado en esta placa. Usa un ESP32 clasico."
#endif

BluetoothSerial SerialBT;

// ========================================
// CONFIGURACION DE PINES DEL DRIVER (L298N)
// ========================================
// Solo se conectan los cuatro pines de direccion. ENA/ENB conservan sus jumpers,
// asi que los motores siempre estan activados a velocidad maxima.
//
// Los motores quedaron conectados "cruzados": el Motor A del L298N mueve la rueda
// DERECHA y el Motor B mueve la rueda IZQUIERDA. A adelante/atras no le afecta
// (ambas ruedas giran igual), pero a los giros si -- por eso los pines estan
// etiquetados segun la rueda fisica. (Intercambiar los dos pares de motor en las
// salidas del L298N seria el equivalente en hardware de este arreglo.)
// Motor derecho (Motor A del L298N)
#define IN1 12   // direccion, derecha
#define IN2 14   // direccion, derecha
// Motor izquierdo (Motor B del L298N)
#define IN3 27   // direccion, izquierda
#define IN4 26   // direccion, izquierda

// ========================================
// FUNCIONES DE AYUDA PARA LOS MOTORES
// ========================================
// La direccion se define con los pares de pines IN; la velocidad es fija (ENA/ENB
// con jumper en alto).
// NOTA: si una rueda gira al "reves", intercambia los dos cables de salida de ese
// motor en la bornera del L298N (o intercambia sus pines IN de arriba).

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void driveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void driveBackward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void spinLeft() {
  // motor izquierdo en reversa, motor derecho adelante -> gira a la izquierda
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);   // motor derecho (A) adelante
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);  // motor izquierdo (B) reversa
}

void spinRight() {
  // motor izquierdo adelante, motor derecho en reversa -> gira a la derecha
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);  // motor derecho (A) reversa
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);   // motor izquierdo (B) adelante
}

// ========================================
// SETUP (CONFIGURACION INICIAL)
// ========================================
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopMotors();

  SerialBT.begin("RobotCar");   // nombre Bluetooth para emparejar desde el telefono
  Serial.println("Bluetooth iniciado. Empareja con 'RobotCar' y luego conecta en la app.");
}

// ========================================
// BUCLE PRINCIPAL
// ========================================
void loop() {
  // Verificacion de seguridad: si el telefono no esta conectado, nunca maneja.
  // (La app envia 'S' al soltar el boton; el Bluetooth Clasico es un flujo
  //  confiable, asi que un "soltar" no se pierde mientras esta conectado. El unico
  //  riesgo de que se dispare solo es una conexion cortada, que esta verificacion maneja.)
  if (!SerialBT.hasClient()) {
    stopMotors();
    return;
  }

  // Cada vez que se presiona se envia un caracter; se actua sobre el y se mantiene
  // ese estado hasta el siguiente caracter (la app envia 'S' al soltar el boton).
  if (SerialBT.available()) {
    char cmd = SerialBT.read();
    switch (cmd) {
      case 'F': driveForward();  break;
      case 'B': driveBackward(); break;
      case 'L': spinLeft();      break;
      case 'R': spinRight();     break;
      case 'S': stopMotors();    break;
      default:  /* ignora codigos de velocidad/luz/diagonales en v1 */ break;
    }
  }
}
