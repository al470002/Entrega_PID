#ifndef SIGUELINEAS_H
#define SIGUELINEAS_H

#include <Arduino.h>

extern int pinesSensores[8];
extern int lecturasSensores[8];
extern int minCalibrado[8];
extern int maxCalibrado[8];
extern int umbralCalibrado;

extern int ultimaPosicion;
extern int lineaDetectada;

void siguelineasInit();
void leerSiguelineas();
void calibrarSiguelineas(int muestras);
int canalEsNegro(int canal);
int calcularPosicionLinea();

float calcularPID(int posicion, float kp, float ki, float kd, float dt);
void resetearPID();

#endif