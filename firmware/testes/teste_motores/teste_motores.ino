/*
  TESTE DE BANCADA - MOTORES (TB6612FNG)
  Mesma pinagem do firmware/pd_base/pid_com_kp_e_kd.ino
  Abra o Monitor Serial em 115200 bps.
  ATENCAO: deixe as rodas suspensas (fora da mesa).
*/

// Motor A (fisicamente: Esquerdo, olhando o robo por tras)
#define enA 9
#define in1 7
#define in2 8

// Motor B (fisicamente: Direito, olhando o robo por tras)
#define enB 3
#define in3 5
#define in4 4

const int VEL_TESTE = 120; // velocidade suave para bancada

void pararTudo() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  analogWrite(enA, 0);

  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  analogWrite(enB, 0);
}

void setup() {
  Serial.begin(115200);

  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  pinMode(enB, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pararTudo();

  Serial.println("=== TESTE DE MOTORES ===");
  Serial.println("Iniciando em 3 segundos...");
  delay(3000);

  // PASSO 1: Motor A positivo (Frente)
  Serial.println("PASSO 1: Motor A POSITIVO (in1=HIGH, in2=LOW)");
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enA, VEL_TESTE);
  delay(2000);
  pararTudo();
  delay(2000);

  // PASSO 2: Motor A negativo (Tras)
  Serial.println("PASSO 2: Motor A NEGATIVO (in1=LOW, in2=HIGH)");
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  analogWrite(enA, VEL_TESTE);
  delay(2000);
  pararTudo();
  delay(2000);

  // PASSO 3: Motor B positivo (Frente)
  Serial.println("PASSO 3: Motor B POSITIVO (in3=HIGH, in4=LOW)");
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enB, VEL_TESTE);
  delay(2000);
  pararTudo();
  delay(2000);

  // PASSO 4: Motor B negativo (Tras)
  Serial.println("PASSO 4: Motor B NEGATIVO (in3=LOW, in4=HIGH)");
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enB, VEL_TESTE);
  delay(2000);
  pararTudo();

  Serial.println("=== TESTE FINALIZADO ===");
}

void loop() {
  // Fica parado ao terminar. Aperte Reset no Arduino para repetir.
}
