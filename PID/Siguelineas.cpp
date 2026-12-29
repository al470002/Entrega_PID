#include "Siguelineas.h"

int pinesSensores[8] = {1, 2, 3, 10, 11, 12, 13, 14};
int lecturasSensores[8] = {0, 0, 0, 0, 0, 0, 0, 0};
int minCalibrado[8] = {4095, 4095, 4095, 4095, 4095, 4095, 4095, 4095};
int maxCalibrado[8] = {0, 0, 0, 0, 0, 0, 0, 0};
int umbralCalibrado = 2500;

int ultimaPosicion = 0;
int lineaDetectada = 0;

static float errorAnteriorPID = 0.0f;
static float integralPID = 0.0f;

static int umbralDeCanal(int canal) {
  if (maxCalibrado[canal] > minCalibrado[canal]) {
    return (minCalibrado[canal] + maxCalibrado[canal]) / 2;
  }
  return umbralCalibrado;
}

static int valorNormalizadoCanal(int canal) {
  int rango = maxCalibrado[canal] - minCalibrado[canal];
  if (rango <= 0) {
    return (lecturasSensores[canal] >= umbralCalibrado) ? 1000 : 0;
  }

  long norm = ((long)(lecturasSensores[canal] - minCalibrado[canal]) * 1000L) / rango;
  if (norm < 0) norm = 0;
  if (norm > 1000) norm = 1000;
  return (int)norm;
}

void siguelineasInit() {
  for (int i = 0; i < 8; i++) {
    pinMode(pinesSensores[i], INPUT);
  }
  ultimaPosicion = 0;
  lineaDetectada = 0;
  resetearPID();
}

void leerSiguelineas() {
  for (int i = 0; i < 8; i++) {
    lecturasSensores[i] = analogRead(pinesSensores[i]);
  }
}

void calibrarSiguelineas(int muestras) {
  long sumaMin = 0;
  long sumaMax = 0;

  for (int i = 0; i < 8; i++) {
    minCalibrado[i] = 4095;
    maxCalibrado[i] = 0;
  }

  for (int n = 0; n < muestras; n++) {
    leerSiguelineas();
    for (int i = 0; i < 8; i++) {
      int v = lecturasSensores[i];
      if (v < minCalibrado[i]) minCalibrado[i] = v;
      if (v > maxCalibrado[i]) maxCalibrado[i] = v;
    }
    delay(10);
  }

  for (int i = 0; i < 8; i++) {
    sumaMin += minCalibrado[i];
    sumaMax += maxCalibrado[i];
  }
  umbralCalibrado = (int)((sumaMin + sumaMax) / 16);
  ultimaPosicion = 0;
  lineaDetectada = 0;
  resetearPID();
}

int canalEsNegro(int canal) {
  if (canal < 0 || canal >= 8) {
    return 0;
  }
  int umbral = umbralDeCanal(canal);
  return (lecturasSensores[canal] >= umbral) ? 1 : 0;
}

int calcularPosicionLinea() {
  const int pesos[8] = {-100, -70, -40, -15, 15, 40, 70, 100};
  long sumaPonderada = 0;
  long sumaPesos = 0;
  int activos = 0;

  for (int i = 0; i < 8; i++) {
    int pesoCanal = valorNormalizadoCanal(i);
    if (pesoCanal > 200) {
      activos++;
    }
    sumaPonderada += (long)pesoCanal * pesos[i];
    sumaPesos += pesoCanal;
  }

  if (activos == 0 || sumaPesos == 0) {
    lineaDetectada = 0;
    return ultimaPosicion;
  }

  lineaDetectada = 1;
  ultimaPosicion = (int)(sumaPonderada / sumaPesos);
  return ultimaPosicion;
}

void resetearPID() {
  errorAnteriorPID = 0.0f;
  integralPID = 0.0f;
}

float calcularPID(int posicion, float kp, float ki, float kd, float dt) {
  if (dt <= 0.0f) {
    dt = 0.001f;
  }

  if (!lineaDetectada) {
    integralPID *= 0.5f;
    errorAnteriorPID = (float)posicion;
    return kp * (float)posicion;
  }

  float error = (float)posicion;
  integralPID += error * dt;

  if (integralPID > 200.0f) integralPID = 200.0f;
  if (integralPID < -200.0f) integralPID = -200.0f;

  float derivada = (error - errorAnteriorPID) / dt;
  errorAnteriorPID = error;

  return (kp * error) + (ki * integralPID) + (kd * derivada);
}