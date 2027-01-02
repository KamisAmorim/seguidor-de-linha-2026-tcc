/*
  ====================================================================
  ROBO SEGUIDOR DE LINHA - TCC 2026 (IFPA CAMPUS OBIDOS)
  CONTROLADOR 2: FUZZY-PD MAMDANI 5x5 (eFLL) — TESTE EM PISTA (SEM HC-05)
  ====================================================================
  - Sem Serial / sem Bluetooth HC-05 (economiza ~192 bytes de RAM no Nano!)
  - Matriz 5x5 (25 regras) com universo de saida bruta estendido (-350..+350 ->
    u_bruta ~+-278); apos aplicar ganhoSaida (Gu = 0.50), a correcao efetiva
    limita-se a aprox. +-139 PWM.
  - Igualdade experimental 100% preservada com pd_sem_hc05.ino:
    mesmo TS_MS = 10 ms, mesmo calcularErro(), mesma recuperacao 999
    e mesma velocidade base adaptativa.

  Requer biblioteca: eFLL (Embedded Fuzzy Logic Library -> #include <Fuzzy.h>)

  DICA DE AJUSTE RAPIDO NA PISTA (SO 1 NUMERO!):
    - Ajuste apenas 'ganhoSaida' (ganho de escala Gu, validado em 0.50):
      * Se tremer/sambar na reta -> diminua (ex: 0.45 ou 0.40)
      * Se abrir demais nas curvas -> aumente (ex: 0.65 ou 0.75)
    - Mantenha velBaseMax/velBaseMin/Kve/Kvd iguais ao PD!
*/

#include <Fuzzy.h>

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
// PARAMETROS COMPARTILHADOS (IDENTICOS AO PD)
// ==========================================

const unsigned long TS_MS = 10; // Periodo fixo de 10 ms (100 Hz)

int velBaseMax   = 230;
int velBaseMin   = 130;
float Kve        = 3.0;
float Kvd        = 4.0;

int velocidadeMax   = 255;
int velocidadeBusca = 220;

int pesos[8] = { -24, -18, -12, -6, 6, 12, 18, 24 };

// Ganho de escala de saida do Fuzzy (Gu) — validado em pista (9,18s, 0 perdas)
float ganhoSaida = 0.50;

// ==========================================
// VARIAVEIS DE ESTADO
// ==========================================

int ultimoErro = 0;
int erroAnterior = 0;
unsigned long ultimoCicloMs = 0;

// ==========================================
// SISTEMA FUZZY MAMDANI 5x5 (eFLL)
// MN = Muito Negativo | N = Negativo | Z = Zero | P = Positivo | MP = Muito Positivo
// ==========================================

Fuzzy *fuzzy = new Fuzzy();

// Entrada 1: Erro [-24 a +24]
FuzzySet *eMN = new FuzzySet(-24, -24, -18, -10);
FuzzySet *eN  = new FuzzySet(-18, -10, -10,   0);
FuzzySet *eZ  = new FuzzySet( -8,   0,   0,   8);
FuzzySet *eP  = new FuzzySet(  0,  10,  10,  18);
FuzzySet *eMP = new FuzzySet( 10,  18,  24,  24);

// Entrada 2: Variacao do Erro [-18 a +18] (escala real por ciclo de 10 ms)
FuzzySet *deMN = new FuzzySet(-18, -18, -12,  -6);
FuzzySet *deN  = new FuzzySet(-12,  -6,  -6,   0);
FuzzySet *deZ  = new FuzzySet( -5,   0,   0,   5);
FuzzySet *deP  = new FuzzySet(  0,   6,   6,  12);
FuzzySet *deMP = new FuzzySet(  6,  12,  18,  18);

// Saida bruta [-350 a +350 -> centroide bruto ~+-278; com Gu=0.50, efetivo ~+-139 PWM]
FuzzySet *uMN = new FuzzySet(-350, -350, -255, -160);
FuzzySet *uN  = new FuzzySet(-200, -110, -110,  -20);
FuzzySet *uZ  = new FuzzySet( -65,    0,    0,   65);
FuzzySet *uP  = new FuzzySet(  20,  110,  110,  200);
FuzzySet *uMP = new FuzzySet( 160,  255,  350,  350);

// Consequentes reutilizaveis (economiza ~400 bytes de SRAM no Nano!)
FuzzyRuleConsequent *consMN = new FuzzyRuleConsequent();
FuzzyRuleConsequent *consN  = new FuzzyRuleConsequent();
FuzzyRuleConsequent *consZ  = new FuzzyRuleConsequent();
FuzzyRuleConsequent *consP  = new FuzzyRuleConsequent();
FuzzyRuleConsequent *consMP = new FuzzyRuleConsequent();

void adicionarRegra(int id, FuzzySet *cErro, FuzzySet *cVar, FuzzyRuleConsequent *conseq) {
  FuzzyRuleAntecedent *antecedente = new FuzzyRuleAntecedent();
  antecedente->joinWithAND(cErro, cVar);
  FuzzyRule *regra = new FuzzyRule(id, antecedente, conseq);
  fuzzy->addFuzzyRule(regra);
}

void configurarFuzzy() {
  FuzzyInput *inErro = new FuzzyInput(1);
  inErro->addFuzzySet(eMN);
  inErro->addFuzzySet(eN);
  inErro->addFuzzySet(eZ);
  inErro->addFuzzySet(eP);
  inErro->addFuzzySet(eMP);
  fuzzy->addFuzzyInput(inErro);

  FuzzyInput *inVar = new FuzzyInput(2);
  inVar->addFuzzySet(deMN);
  inVar->addFuzzySet(deN);
  inVar->addFuzzySet(deZ);
  inVar->addFuzzySet(deP);
  inVar->addFuzzySet(deMP);
  fuzzy->addFuzzyInput(inVar);

  FuzzyOutput *outCorr = new FuzzyOutput(1);
  outCorr->addFuzzySet(uMN);
  outCorr->addFuzzySet(uN);
  outCorr->addFuzzySet(uZ);
  outCorr->addFuzzySet(uP);
  outCorr->addFuzzySet(uMP);
  fuzzy->addFuzzyOutput(outCorr);

  consMN->addOutput(uMN);
  consN->addOutput(uN);
  consZ->addOutput(uZ);
  consP->addOutput(uP);
  consMP->addOutput(uMP);

  FuzzySet *erros[5] = { eMN, eN, eZ, eP, eMP };
  FuzzySet *vars[5]  = { deMN, deN, deZ, deP, deMP };

  FuzzyRuleConsequent *tabela[5][5] = {
    { consMN, consMN, consMN, consN,  consZ  },
    { consMN, consMN, consN,  consZ,  consP  },
    { consMN, consN,  consZ,  consP,  consMP },
    { consN,  consZ,  consP,  consMP, consMP },
    { consZ,  consP,  consMP, consMP, consMP }
  };

  int idRegra = 1;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      adicionarRegra(idRegra++, erros[i], vars[j], tabela[i][j]);
    }
  }
}

int calcularFuzzy(int erro, int variacaoErro) {
  float eLim  = constrain((float)erro, -24.0, 24.0);
  float deLim = constrain((float)variacaoErro, -18.0, 18.0);

  fuzzy->setInput(1, eLim);
  fuzzy->setInput(2, deLim);

  if (!fuzzy->fuzzify()) {
    return 0;
  }

  float saida = fuzzy->defuzzify(1) * ganhoSaida;
  return (int)constrain(saida, -255.0, 255.0);
}

// ==========================================
// ACIONAMENTO, ERRO E VEL. BASE ADAPTATIVA
// (100% IDENTICOS AO pd_sem_hc05.ino)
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
    return 999;
  }

  return soma / quantidade;
}

int calcularVelocidadeBase(int erro, int derivada) {
  float reducao = (Kve * abs(erro)) + (Kvd * abs(derivada));
  int vBase = (int)(velBaseMax - reducao);
  return constrain(vBase, velBaseMin, velBaseMax);
}

// ==========================================
// SETUP E LOOP COM PERIODO FIXO (TS_MS)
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

  configurarFuzzy();

  parar();
  delay(1000);
  ultimoCicloMs = millis();
}

void loop() {
  unsigned long agora = millis();
  if (agora - ultimoCicloMs < TS_MS) {
    return;
  }
  ultimoCicloMs = agora;

  int erro = calcularErro();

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

  int derivada = erro - erroAnterior;
  int correcao = calcularFuzzy(erro, derivada);

  erroAnterior = erro;
  if (erro != 0) {
    ultimoErro = erro;
  }

  int velBase = calcularVelocidadeBase(erro, derivada);
  int velEsq  = constrain(velBase - correcao, -velocidadeMax, velocidadeMax);
  int velDir  = constrain(velBase + correcao, -velocidadeMax, velocidadeMax);

  mover(velEsq, velDir);
}
