
/*
  ROBO SEGUIDOR DE LINHA
  CONTROLE PROPORCIONAL + DERIVATIVO (PD)

  Arduino Nano
  Ponte H TB6612FNG
  Sensor QTR8 Digital
*/

// ==========================================
// MOTORES - TB6612FNG
// ==========================================

// Motor A - DIREITO
#define enA 9
#define in1 7
#define in2 8

// Motor B - ESQUERDO
#define enB 3
#define in3 5
#define in4 4

// STBY ligado diretamente ao 5V

// ==========================================
// SENSORES QTR8 DIGITAL
// ==========================================

#define sensor01 2
#define sensor02 A3
#define sensor03 6
#define sensor04 A1
#define sensor05 A0
#define sensor06 10
#define sensor07 11
#define sensor08 12

// IR ligado diretamente ao 5V

// Alterar para LOW se preto retornar 0
#define LINHA_PRETA HIGH

// ==========================================
// CONTROLE PD
// ==========================================

float Kp = 12;
float Kd = 16;

int velocidadeBase = 255;
int velocidadeMax = 255;
int velocidadeBusca = 255;

// ==========================================
// PESOS DOS SENSORES
// ==========================================

int pesos[8] = {
  -24, -18, -12, -6,
    6,  12,  18, 24
};

// ==========================================
// CONTROLE DO ERRO
// ==========================================

int ultimoErro = 0;
int erroAnterior = 0;

// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  // Motores
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Sensores
  pinMode(sensor01, INPUT);
  pinMode(sensor02, INPUT);
  pinMode(sensor03, INPUT);
  pinMode(sensor04, INPUT);
  pinMode(sensor05, INPUT);
  pinMode(sensor06, INPUT);
  pinMode(sensor07, INPUT);
  pinMode(sensor08, INPUT);

  parar();

  delay(1000);
}

// ==========================================
// MOTOR A - DIREITO
// ==========================================

void motorA(int velocidade) {

  velocidade = constrain(
    velocidade, -velocidadeMax, velocidadeMax
  );

  if (velocidade > 0) {

    // Frente
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);

  } else if (velocidade < 0) {

    // Tras
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);

  } else {

    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }

  analogWrite(enA, abs(velocidade));
}

// ==========================================
// MOTOR B - ESQUERDO
// ==========================================

void motorB(int velocidade) {

  velocidade = constrain(
    velocidade, -velocidadeMax, velocidadeMax
  );

  if (velocidade > 0) {

    // Frente
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);

  } else if (velocidade < 0) {

    // Tras
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);

  } else {

    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
  }

  analogWrite(enB, abs(velocidade));
}

// ==========================================
// CONTROLAR MOTORES
// ==========================================

void mover(int velocidadeA, int velocidadeB) {

  motorA(velocidadeA);
  motorB(velocidadeB);
}

// ==========================================
// PARAR
// ==========================================

void parar() {
  mover(0, 0);
}

// ==========================================
// CALCULAR ERRO
// ==========================================

int calcularErro() {

  int sensores[8];

  sensores[0] = digitalRead(sensor01);
  sensores[1] = digitalRead(sensor02);
  sensores[2] = digitalRead(sensor03);
  sensores[3] = digitalRead(sensor04);
  sensores[4] = digitalRead(sensor05);
  sensores[5] = digitalRead(sensor06);
  sensores[6] = digitalRead(sensor07);
  sensores[7] = digitalRead(sensor08);

  int soma = 0;
  int quantidade = 0;

  for (int i = 0; i < 8; i++) {

    if (sensores[i] == LINHA_PRETA) {

      soma += pesos[i];
      quantidade++;
    }
  }

  // Linha perdida
  if (quantidade == 0) {
    return 999;
  }

  return soma / quantidade;
}

// ==========================================
// LOOP PRINCIPAL
// ==========================================

void loop() {

  int erro = calcularErro();

  // ========================================
  // LINHA PERDIDA
  // ========================================

  if (erro == 999) {

    if (ultimoErro < 0) {

      // Procura para esquerda
      mover(velocidadeBusca, -velocidadeBusca);

    } else if (ultimoErro > 0) {

      // Procura para direita
      mover(-velocidadeBusca, velocidadeBusca);

    } else {

      parar();
    }

    // Evita pico derivativo ao recuperar linha
    erroAnterior = ultimoErro;

    delay(5);
    return;
  }

  // ========================================
  // CONTROLE DERIVATIVO
  // ========================================

  int derivada = erro - erroAnterior;

  // ========================================
  // CONTROLE PD
  // ========================================

  float correcao = (Kp * erro) + (Kd * derivada);

  // ========================================
  // ATUALIZAR ERROS
  // ========================================

  erroAnterior = erro;

  if (erro != 0) {
    ultimoErro = erro;
  }

  // ========================================
  // CALCULAR VELOCIDADES
  // ========================================

  // Motor A = DIREITO
  // Motor B = ESQUERDO

  int velocidadeA = velocidadeBase - correcao;
  int velocidadeB = velocidadeBase + correcao;

  // ========================================
  // LIMITAR VELOCIDADES
  // ========================================

  velocidadeA = constrain(
    velocidadeA, -velocidadeMax, velocidadeMax
  );

  velocidadeB = constrain(
    velocidadeB, -velocidadeMax, velocidadeMax
  );

  // ========================================
  // MOVER MOTORES
  // ========================================

  mover(velocidadeA, velocidadeB);

  // ========================================
  // MONITOR SERIAL
  // ========================================

  Serial.print("Erro: ");
  Serial.print(erro);

  Serial.print(" | Derivada: ");
  Serial.print(derivada);

  Serial.print(" | Correcao: ");
  Serial.print(correcao);

  Serial.print(" | Motor A: ");
  Serial.print(velocidadeA);

  Serial.print(" | Motor B: ");
  Serial.println(velocidadeB);

  delay(5);
}
