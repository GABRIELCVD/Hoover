// Teste da barra seguidora de linha (5 sensores) — sem motores.
// Alimente a barra com 5 V e GND. Sensores a 3-8 mm do chão.
// Use fita isolante preta sobre piso claro e veja no Monitor Serial
// se cada sensor muda de 0 para 1. Ajuste o trimpot de cada módulo
// até a troca ficar nítida.

const int S[5] = {A0, A1, A2, A3, A4};

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 5; i++) pinMode(S[i], INPUT);
}

void loop() {
  for (int i = 0; i < 5; i++) Serial.print(digitalRead(S[i]));
  Serial.println();
  delay(100);
}
