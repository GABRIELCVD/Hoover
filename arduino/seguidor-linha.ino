// Seguidor de linha PD — barra de 5 sensores (A0..A4)
// Ajuste primeiro o Kp (com Kd = 0) até seguir a linha,
// depois aumente o Kd para tirar o balanço.
// Se a linha preta ler LOW no seu módulo, troque LINHA para LOW.

#include <Servo.h>

#define A_1A 5
#define A_1B 6
#define B_1A 3
#define B_1B 11

const int S[5] = {A0, A1, A2, A3, A4};
const int PESO[5] = {-2, -1, 0, 1, 2};
#define LINHA HIGH        // troque para LOW se o seu módulo for ao contrário
const int BASE = 100;
float Kp = 25, Kd = 15, erroAnt = 0;

void setup() {
  Serial.begin(115200);
  pinMode(A_1A, OUTPUT); pinMode(A_1B, OUTPUT);
  pinMode(B_1A, OUTPUT); pinMode(B_1B, OUTPUT);
  for (int i = 0; i < 5; i++) pinMode(S[i], INPUT);
  parar();
  delay(1000);
}

void loop() {
  int soma = 0, n = 0;
  for (int i = 0; i < 5; i++)
    if (digitalRead(S[i]) == LINHA) { soma += PESO[i]; n++; }

  float erro;
  if (n == 0) erro = (erroAnt > 0) ? 3 : -3;   // perdeu a linha: continua para o último lado
  else erro = (float)soma / n;

  float corr = Kp * erro + Kd * (erro - erroAnt);
  erroAnt = erro;
  mover(BASE + corr, BASE - corr);
  delay(5);
}

// -255..255; positivo = frente
void setMotor(int p1, int p2, int v) {
  v = constrain(v, -255, 255);
  if (v >= 0) { analogWrite(p1, v);  analogWrite(p2, 0); }
  else        { analogWrite(p1, 0);  analogWrite(p2, -v); }
}
void mover(int esq, int dir) {
  setMotor(A_1A, A_1B, esq);
  setMotor(B_1B, B_1A, dir);   // motor B montado espelhado
}
void parar() { mover(0, 0); }
