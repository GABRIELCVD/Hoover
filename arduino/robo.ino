// Robô 4 rodas — desvio de obstáculo com PWM, bumper e servo
// Arduino Uno + HC-SR04 + barra de linha + ponte H (L298N ou HG7881/L9110S)
// Se um motor andar ao contrário, troque os dois pinos dele nos #define.

#include <Servo.h>

#define A_1A 5
#define A_1B 6
#define B_1A 3
#define B_1B 11
#define TRIG_PIN 7
#define ECHO_PIN 8
#define SERVO_PIN 9
#define BUMPER_E 2   // microswitch entre o pino e o GND
#define BUMPER_D 4

const int VEL_MAX = 160;     // 0-255: comece baixo e vá subindo
const int VEL_MIN = 70;      // abaixo disso os motores podem não girar
const int DIST_PARAR = 15;   // cm
const int DIST_LENTO = 60;   // cm

Servo cabeca;

void setup() {
  Serial.begin(115200);
  pinMode(A_1A, OUTPUT); pinMode(A_1B, OUTPUT);
  pinMode(B_1A, OUTPUT); pinMode(B_1B, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  pinMode(BUMPER_E, INPUT_PULLUP); pinMode(BUMPER_D, INPUT_PULLUP);
  cabeca.attach(SERVO_PIN);
  cabeca.write(90);
  parar();
  delay(1000);
}

void loop() {
  int d = lerDistancia();
  bool bateu = digitalRead(BUMPER_E) == LOW || digitalRead(BUMPER_D) == LOW;

  if (bateu || d < DIST_PARAR) {
    desviar();
    return;
  }
  // quanto mais perto, mais devagar
  int v = map(constrain(d, DIST_PARAR, DIST_LENTO), DIST_PARAR, DIST_LENTO, VEL_MIN, VEL_MAX);
  mover(v, v);
}

void desviar() {
  parar(); delay(150);
  mover(-VEL_MIN - 20, -VEL_MIN - 20); delay(400);   // ré
  parar();
  cabeca.write(150); delay(400); int dE = lerMediana();   // ajuste 150/30 conforme a montagem do servo
  cabeca.write(30);  delay(700); int dD = lerMediana();
  cabeca.write(90);  delay(400);
  if (dE > dD) mover(-130, 130); else mover(130, -130);   // gira para o lado mais livre
  delay(350);
  parar();
}

int lerDistancia() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long t = pulseIn(ECHO_PIN, HIGH, 12000);   // ~2 m
  if (t == 0) return 999;                    // sem eco: espaço aberto OU superfície torta
  return t * 0.034 / 2;
}

int lerMediana() {
  int a = lerDistancia(), b = lerDistancia(), c = lerDistancia();
  return max(min(a, b), min(max(a, b), c));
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
