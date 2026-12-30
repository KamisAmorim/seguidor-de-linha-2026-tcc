/*
  ====================================================================
  ROBO SEGUIDOR DE LINHA - TCC 2026 (IFPA CAMPUS OBIDOS)
  CONTROLADOR 1: PROPORCIONAL-DERIVATIVO (PD) EVOLUIDO
  ====================================================================
  Hardware:
    - Arduino Nano (ATmega328P)
    - Ponte H TB6612FNG (STBY em 5V)
    - Array QTR-8 Digital (8 canais, IR em 5V, HIGH na linha preta)
    - Telemetria Bluetooth HC-05 na Serial fisica (D0/D1 @ 115200 bps)

  Melhorias para igualdade experimental com o Fuzzy:
    1. Periodo de amostragem fixo (TS_MS = 10 ms) com millis()
    2. Velocidade base adaptativa por |erro| e |derivada|
    3. Recuperacao de linha perdida (999) com trava anti-pico derivativo
    4. Telemetria CSV enxuta: tempo_ms,erro,derivada,correcao
    5. Convencao padronizada olhando por tras:
         Motor A (D9, D7, D8) = Roda ESQUERDA
         Motor B (D3, D5, D4) = Roda DIREITA
         sensor08 (+24) = Extrema Esquerda ... sensor01 (-24) = Extrema Direita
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

const unsigned long TS_MS = 10; // Periodo de amostragem fixo (100 Hz)

// Velocidade base adaptativa: Vbase = constrain(Vmax - Kve*|e| - Kvd*|de|, Vmin, Vmax)
int velBaseMax   = 230; // Reta alinhada (deixa margem ate 255 p/ roda externa!)
int velBaseMin   = 130; // Curva fechada
float Kve        = 3.0; // Reducao proporcional ao |erro| (segura na curva)
float Kvd        = 4.0; // Reducao proporcional a |derivada| (freia na entrada)

int velocidadeMax   = 255;
int velocidadeBusca = 220;

int pesos[8] = { -24, -18, -12, -6, 6, 12, 18, 24 };

// ==========================================
// GANHOS DO CONTROLADOR PD (VALIDADOS COM HC-05: 9,02s, IAE=90,86, TVu=8516)
// ==========================================

float Kp = 5.5;
float Kd = 3.0;

// ==========================================
// VARIAVEIS DE ESTADO
// ==========================================

int ultimoErro = 0;
int erroAnterior = 0;
unsigned long ultimoCicloMs = 0;
bool rodando = false; // Inicia PARADO aguardando comando 'G' (Go) via Bluetooth ('S' = Stop)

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
// TELEMETRIA CSV ENXUTA PARA BLUETOOTH HC-05
// Formato: tempo_ms,erro,derivada,correcao
// ==========================================

void enviarTelemetriaCSV(unsigned long tempoMs, int erro, int derivada, int correcao) {
  Serial.print(tempoMs);
  Serial.print(',');
  Serial.print(erro);
  Serial.print(',');
  Serial.print(derivada);
  Serial.print(',');
  Serial.println(correcao);
}

// ==========================================
// SETUP
// ==========================================

void setup() {
  // Nota: desconectar o HC-05 dos pinos D0/D1 ao gravar via USB
  Serial.begin(115200);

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

void verificarComandosBluetooth() {
  while (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'G' || cmd == 'g') {
      rodando = true;
      erroAnterior = 0;
      ultimoErro = 0;
      ultimoCicloMs = millis();
    } else if (cmd == 'S' || cmd == 's') {
      rodando = false;
      parar();
    }
  }
}

void loop() {
  verificarComandosBluetooth();

  if (!rodando) {
    parar();
    return;
  }

  unsigned long agora = millis();
  if (agora - ultimoCicloMs < TS_MS) {
    return;
  }
  ultimoCicloMs = agora;

  int erro = calcularErro();

  // 1. Rotina de recuperacao de linha perdida (registra 999 explicitamente na telemetria)
  if (erro == 999) {
    int cmdBusca = 0;
    if (ultimoErro < 0) {
      // Linha saiu pela direita -> gira para a direita
      mover(velocidadeBusca, -velocidadeBusca);
      cmdBusca = -velocidadeBusca;
    } else if (ultimoErro > 0) {
      // Linha saiu pela esquerda -> gira para a esquerda
      mover(-velocidadeBusca, velocidadeBusca);
      cmdBusca = velocidadeBusca;
    } else {
      parar();
      cmdBusca = 0;
    }

    // Previne pico derivativo ao reencontrar a faixa
    erroAnterior = ultimoErro;
    enviarTelemetriaCSV(agora, 999, 0, cmdBusca);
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

  // 6. Envio de telemetria (~15 bytes @ 115200 bps -> ~1.3 ms)
  enviarTelemetriaCSV(agora, erro, derivada, correcao);
}
