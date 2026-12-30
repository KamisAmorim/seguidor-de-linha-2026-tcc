# 🧪 Testes e Calibração

Registro dos testes em bancada, sintonia guiada por telemetria e **coleta experimental oficial** comparando o controlador **PD Clássico** e o controlador **Fuzzy-PD Mamdani 5×5 (`eFLL`)**.

---

## 1. Validação de Bancada (2026-12-24)

Referência adotada: **olhando o robô por trás** (perspectiva do motorista).

- **Motores (TB6612FNG, PWM de teste = 120):**
  - **Motor A** (`enA=D9, in1=D7, in2=D8`) = **Esquerdo** — gira para **frente** com velocidade positiva.
  - **Motor B** (`enB=D3, in3=D5, in4=D4`) = **Direito** — gira para **frente** com velocidade positiva.
- **Sensores (QTR-8 Digital):**
  - **Linha preta:** `1` (`HIGH`) | **Fundo branco:** `0` (`LOW`).
  - Centralizado: `Erro = 0` | Linha sob `S8` (esquerda): `+24` | Linha sob `S1` (direita): `-24`.

---

## 2. Coleta Experimental Oficial com Telemetria HC-05 (2026-12-30)

**Condições experimentais padronizadas:**
- **Hardware idêntico:** Arduino Nano, TB6612FNG, 2× N20 (`1000 RPM @ 12 V`), QTR-8 Digital, capacitor `100 µF / 16 V`, HC-05 a `115200 bps` com partida/parada remota (`G`/`S`) e log explícito de perda de linha (`erro = 999`).
- **Tensão inicial das baterias 2S Li-ion:** **`8,10 V`** no bloco PD e **`8,13 V`** no bloco Fuzzy *(diferença de apenas `0,03 V`)*.
- **Rotinas compartilhadas:** `TS_MS = 10 ms` (`100 Hz`), velocidade base adaptativa (`velBaseMax = 230`, `velBaseMin = 130`, `Kve = 3.0`, `Kvd = 4.0`) e recuperação `999` com prevenção de pico derivativo.
- **Dados brutos:** disponíveis em [`telemetria/dados_oficiais/`](../telemetria/dados_oficiais/) e gráficos em [`telemetria/graficos/`](../telemetria/graficos/).

### 2.1 Resultados Consolidados ($n = 5$ voltas válidas por controlador)

| Métrica | PD Clássico (`Kp=5,5; Kd=3,0`) | Fuzzy-PD 5×5 (`Gu=0,50`) | Diferença (Fuzzy vs. PD) |
| :--- | :---: | :---: | :---: |
| **Período real de amostragem (`dt`)** | `10,04 ± 0,00 ms` | `10,04 ± 0,00 ms` | `0,0%` *(idêntico)* |
| **Tempo de volta** | **`9,10 ± 0,12 s`** | `9,39 ± 0,11 s` | `+3,2%` (`+0,29 s`) |
| **Eventos de perda de linha (`999`)** | `0,80 ± 0,45` *(4/5 voltas)* | **`0,20 ± 0,45`** *(4/5 com ZERO)* | **`-75,0%`** |
| **Tempo em recuperação (`999`)** | `52,2 ± 34,5 ms` | **`8,0 ± 17,9 ms`** | **`-84,7%`** |
| **IAE** *(erro absoluto acumulado)* | `96,34 ± 2,24` | **`83,44 ± 0,38`** | **`-13,4%`** |
| **MAE** *(erro absoluto médio)* | `10,62 ± 0,18` | **`8,87 ± 0,12`** | **`-16,5%`** |
| **ISE** *(erro quadrático acumulado)* | `1.579,1 ± 51,0` | **`1.160,4 ± 22,0`** | **`-26,5%`** |
| **RMSE** *(raiz do erro quadrático médio)* | `13,18 ± 0,19` | **`11,10 ± 0,16`** | **`-15,8%`** |
| **Permanência centralizada (`\|e\| ≤ 6`)** | `42,8 ± 0,8%` | **`47,0 ± 0,9%`** | **`+4,2 p.p.`** |
| **Permanência na borda (`\|e\| > 12`)** | `40,9 ± 0,9%` | **`32,5 ± 0,9%`** | **`-8,5 p.p.`** |
| **Esforço / Variação Total ($TV_u$)** | **`9.064 ± 188`** | `21.149 ± 684` | `+133,3%` |
| **Média de `\|correção\|` (PWM)** | **`59,51 ± 1,02`** | `67,62 ± 0,72` | `+13,6%` |

### 2.2 Custo Computacional no Arduino Nano (ATmega328P)

| Recurso | PD Clássico (`pd_evoluido.ino`) | Fuzzy-PD 5×5 (`fuzzy_mamdani_5x5.ino`) |
| :--- | :---: | :---: |
| **Memória Flash (máx. `30.720 B`)** | **`4.906 bytes (15%)`** | `15.330 bytes (49%)` (`3,1×` maior) |
| **SRAM Estática (máx. `2.048 B`)** | **`213 bytes (10%)`** | `265 bytes (12%)` + *heap* dinâmico (`eFLL`) |
| **Frequência Efetiva Real** | `~99,6 Hz` (`10,04 ms`) | `~99,6 Hz` (`10,04 ms`) |

### 2.3 Síntese Experimental
- **Precisão e segurança nas curvas:** o **Fuzzy-PD Mamdani 5×5** reduziu o **IAE em 13,4%**, o **ISE em 26,5%** e o tempo em perda de linha em **84,7%** (concluindo 4 de 5 voltas sem nenhuma perda de linha).
- **Velocidade, suavidade e leveza computacional:** o **PD Clássico** completou a pista **0,29 s mais rápido**, exigiu **57% menos variação de esforço nos motores ($TV_u$)** e consumiu **menos de um terço da memória Flash** do ATmega328P.
