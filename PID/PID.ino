#include <Arduino.h>
#include "Motores.h"
#include "Siguelineas.h"

float kp = 1.4f;
float ki = 0.0f;
float kd = 0.8f;

int velBase = 150;
unsigned long ultimoTiempo = 0;

void setup() {
  pinMode(m1_adelante, OUTPUT);
  pinMode(m1_atras, OUTPUT);
  pinMode(m2_adelante, OUTPUT);
  pinMode(m2_atras, OUTPUT);
  parar();

  siguelineasInit();
  calibrarSiguelineas(150);

  ultimoTiempo = micros();
}

void loop() {
  unsigned long ahora = micros();
  float dt = (ahora - ultimoTiempo) / 1000000.0f;
  ultimoTiempo = ahora;

  leerSiguelineas();
  int pos = calcularPosicionLinea();
  float giro = calcularPID(pos, kp, ki, kd, dt);

  if (!lineaDetectada) {
    if (ultimaPosicion < -15) {
      moverMotor(m1_adelante, m1_atras, -90);
      moverMotor(m2_adelante, m2_atras, 130);
    } else if (ultimaPosicion > 15) {
      moverMotor(m1_adelante, m1_atras, 130);
      moverMotor(m2_adelante, m2_atras, -90);
    } else {
      avanzar(100);
    }
    return;
  }

  if (pos > -5 && pos < 5) {
    avanzar(velBase);
    return;
  }

  int velIzq = (int)(velBase + giro);
  int velDer = (int)(velBase - giro);

  moverMotor(m1_adelante, m1_atras, velIzq);
  moverMotor(m2_adelante, m2_atras, velDer);
}