#include "Motores.h"

int m1_adelante = 4;
int m1_atras    = 5;
int m2_adelante = 6;
int m2_atras    = 7;

static int limitarPwm(int v) {
  if (v > 255) return 255;
  if (v < -255) return -255;
  return v;
}

void moverMotor(int pinAdelante, int pinAtras, int vel) {
  vel = limitarPwm(vel);
  if (vel > 0) {
    analogWrite(pinAdelante, vel);
    analogWrite(pinAtras, 0);
  } else if (vel < 0) {
    analogWrite(pinAdelante, 0);
    analogWrite(pinAtras, -vel);
  } else {
    analogWrite(pinAdelante, 0);
    analogWrite(pinAtras, 0);
  }
}

void avanzar(int vel) {
  moverMotor(m1_adelante, m1_atras, vel);
  moverMotor(m2_adelante, m2_atras, vel);
}

void retroceder(int vel) {
  moverMotor(m1_adelante, m1_atras, -vel);
  moverMotor(m2_adelante, m2_atras, -vel);
}

void parar() {
  moverMotor(m1_adelante, m1_atras, 0);
  moverMotor(m2_adelante, m2_atras, 0);
}