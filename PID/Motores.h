#ifndef MOTORES_H
#define MOTORES_H

#include <Arduino.h>

extern int m1_adelante;
extern int m1_atras;
extern int m2_adelante;
extern int m2_atras;

void moverMotor(int pinAdelante, int pinAtras, int vel);
void avanzar(int vel);
void retroceder(int vel);
void parar();

#endif