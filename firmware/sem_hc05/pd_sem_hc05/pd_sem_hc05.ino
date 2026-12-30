/*
  ====================================================================
  ROBO SEGUIDOR DE LINHA - TCC 2026 (IFPA CAMPUS OBIDOS)
  CONTROLADOR 1: PD EVOLUIDO — VERSAO DE TESTE EM PISTA (SEM HC-05)
  ====================================================================
  - Sem Serial / sem Bluetooth HC-05 (loop 100% limpo para testar na pista)
  - Periodo de amostragem fixo: TS_MS = 10 ms (100 Hz)
  - Velocidade base adaptativa por |erro| e |derivada|
  - Recuperacao de linha perdida (999) com trava anti-pico derivativo

  Convencao validada em bancada (olhando o robo por tras):
    - Motor A (D9, D7, D8) = Roda ESQUERDA
    - Motor B (D3, D5, D4) = Roda DIREITA
    - sensor08 (+24) = Extrema Esquerda ... sensor01 (-24) = Extrema Direita

  DICA DE AJUSTE RAPIDO NA PISTA:
    - Se estiver rapido demais e saindo nas curvas: reduza velBaseMax (ex: 200) e velBaseMin (ex: 110)
    - Se estiver "balancando" (zigue-zague) na reta: aumente um pouco Kd ou reduza Kp
    - Se estiver demorando pra virar na curva: aumente um pouco Kp
*/

// ==========================================
// PINOS - PONTE H TB6612FNG (vista traseira)
// ==========================================

// Motor A - RODA ESQUERDA
#define enA 9
#define in1 7
#define in2 8

// Motor B - RODA DIREITA
#define enB 3
#define in3 5
#define in4 4

// ==========================================
// PINOS - SENSORES QTR-8 DIGITAL
// ==========================================

#define sensor01 2   // Extrema Direita (-24)
#define sensor02 A3  // Direita         (-18)
#define sensor03 6   // Centro-Direita  (-12)
#define sensor04 A1  // Centro (dir.)   ( -6)
#define sensor05 A0  // Centro (esq.)   ( +6)
#define sensor06 10  // Centro-Esquerda (+12)
#define sensor07 11  // Esquerda        (+18)
#define sensor08 12  // Extrema Esquerda(+24)

#define LINHA_PRETA HIGH

// ==========================================
// PARAMETROS COMPARTILHADOS (IGUAIS NO FUZZY)
// ==========================================

const unsigned long TS_MS = 10; // Periodo fixo de 10 ms (100 Hz)

// Velocidade base adaptativa: Vbase = constrain(Vmax - Kve*|e| - Kvd*|de|, Vmin, Vmax)
int velBaseMax   = 230; // Velocidade nas retas alinhadas
int velBaseMin   = 130; // Velocidade nas curvas fechadas
float Kve        = 3.0; // Reducao proporcional ao |erro|
float Kvd        = 4.0; // Reducao proporcional a |derivada|

int velocidadeMax   = 255;
int velocidadeBusca = 220;

int pesos[8] = { -24, -18, -12, -6, 6, 12, 18, 24 };

// ==========================================
// GANHOS DO CONTROLADOR PD (VALIDADOS EM PISTA: 9,02s)
// ==========================================

float Kp = 5.5;
float Kd = 3.0;

// ==========================================
// VARIAVEIS DE ESTADO
// ==========================================

int ultimoErro = 0;
int erroAnterior = 0;
unsigned long ultimoCicloMs = 0;

// ==========================================
// ACIONAMENTO DOS MOTORES
// ==========================================

void motorEsquerdo(int velocidade) {
  velocidade = constrain(velocidade, -velocidadeMax, velocidadeMax);
  if (velocidade > 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  } else if (velocidade < 0) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  } else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }
  analogWrite(enA, abs(velocidade));
}

void motorDireito(int velocidade) {
  velocidade = constrain(velocidade, -velocidadeMax, velocidadeMax);
  if (velocidade > 0) {
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
  } else if (velocidade < 0) {
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  } else {
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
  }
  analogWrite(enB, abs(velocidade));
}

void mover(int velEsq, int velDir) {
  motorEsquerdo(velEsq);
  motorDireito(velDir);
}

void parar() {
  mover(0, 0);
}

// ==========================================
// CALCULO DO ERRO (MEDIA PONDERADA DISCRETA)
// ==========================================

int calcularErro() {
  int leituras[8] = {
    digitalRead(sensor01),
    digitalRead(sensor02),
    digitalRead(sensor03),
    digitalRead(sensor04),
    digitalRead(sensor05),
    digitalRead(sensor06),
    digitalRead(sensor07),
    digitalRead(sensor08)
  };

  int soma = 0;
  int quantidade = 0;

  for (int i = 0; i < 8; i++) {
    if (leituras[i] == LINHA_PRETA) {
      soma += pesos[i];
      quantidade++;
    }
  }

  if (quantidade == 0) {
    return 999; // Sentinela de linha perdida
  }

  return soma / quantidade;
}

// ==========================================
// VELOCIDADE BASE ADAPTATIVA (COMPARTILHADA)
// ==========================================

int calcularVelocidadeBase(int erro, int derivada) {
  float reducao = (Kve * abs(erro)) + (Kvd * abs(derivada));
  int vBase = (int)(velBaseMax - reducao);
  return constrain(vBase, velBaseMin, velBaseMax);
}

// ==========================================
// SETUP
// ==========================================

void setup() {
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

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
  ultimoCicloMs = millis();
}

// ==========================================
// LOOP PRINCIPAL COM PERIODO FIXO (TS_MS)
// ==========================================

void loop() {
  unsigned long agora = millis();
  if (agora - ultimoCicloMs < TS_MS) {
    return;
  }
  ultimoCicloMs = agora;

  int erro = calcularErro();

  // 1. Rotina de recuperacao de linha perdida
  if (erro == 999) {
    if (ultimoErro < 0) {
      mover(velocidadeBusca, -velocidadeBusca);
    } else if (ultimoErro > 0) {
      mover(-velocidadeBusca, velocidadeBusca);
    } else {
      parar();
    }
    erroAnterior = ultimoErro;
    return;
  }

  // 2. Variacao discreta do erro
  int derivada = erro - erroAnterior;

  // 3. Lei de controle PD
  int correcao = (int)constrain((Kp * erro) + (Kd * derivada), -255.0, 255.0);

  // 4. Atualizacao de memorias
  erroAnterior = erro;
  if (erro != 0) {
    ultimoErro = erro;
  }

  // 5. Velocidade base adaptativa + mistura diferencial
  int velBase = calcularVelocidadeBase(erro, derivada);
  int velEsq  = constrain(velBase - correcao, -velocidadeMax, velocidadeMax);
  int velDir  = constrain(velBase + correcao, -velocidadeMax, velocidadeMax);

  mover(velEsq, velDir);
}
