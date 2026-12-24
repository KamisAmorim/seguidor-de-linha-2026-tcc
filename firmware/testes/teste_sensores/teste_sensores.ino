/*
  TESTE DE BANCADA - SENSORES QTR-8 DIGITAL
  Mesma pinagem do firmware/pd_base/pid_com_kp_e_kd.ino
  Motores permanecem desligados.
  Abra o Monitor Serial em 115200 bps.
*/

// Motores (mantidos desligados)
#define enA 9
#define enB 3

// Sensores QTR-8 Digital
// Ordem fisica validada (olhando por tras, esquerda -> direita):
// S8 (+24), S7 (+18), S6 (+12), S5 (+6), S4 (-6), S3 (-12), S2 (-18), S1 (-24)
#define sensor01 2
#define sensor02 A3
#define sensor03 6
#define sensor04 A1
#define sensor05 A0
#define sensor06 10
#define sensor07 11
#define sensor08 12

#define LINHA_PRETA HIGH

int pesos[8] = { -24, -18, -12, -6, 6, 12, 18, 24 };
int pinos[8] = { sensor01, sensor02, sensor03, sensor04, sensor05, sensor06, sensor07, sensor08 };

void setup() {
  Serial.begin(115200);

  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  analogWrite(enA, 0);
  analogWrite(enB, 0);

  for (int i = 0; i < 8; i++) {
    pinMode(pinos[i], INPUT);
  }

  Serial.println("=== TESTE DE SENSORES QTR-8 ===");
  Serial.println("Passe algo preto da ESQUERDA para a DIREITA embaixo do sensor.");
}

void loop() {
  int soma = 0;
  int qtd = 0;

  for (int i = 0; i < 8; i++) {
    int val = digitalRead(pinos[i]);
    Serial.print("S");
    Serial.print(i + 1);
    Serial.print(":");
    Serial.print(val);
    Serial.print(" ");

    if (val == LINHA_PRETA) {
      soma += pesos[i];
      qtd++;
    }
  }

  Serial.print(" | Erro: ");
  if (qtd == 0) {
    Serial.println("999 (sem linha)");
  } else {
    Serial.println(soma / qtd);
  }

  delay(250);
}
