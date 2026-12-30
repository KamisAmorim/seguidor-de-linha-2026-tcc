# 🏗️ Arquitetura do Sistema

Este documento descreve a arquitetura consolidada de hardware, firmware e telemetria sem fio do robô seguidor de linha desenvolvido para o TCC (2026).

## Diagrama de Blocos

```mermaid
flowchart LR
    BAT["2x Li-ion 18650 em série (7,4 V - 8,4 V)"] --> CAP["Chave Geral + Capacitor 100 µF / 16 V"]
    CAP -->|"VIN (7,4-8,4 V)"| MCU["Arduino Nano (ATmega328P)"]
    CAP -->|"VM (7,4-8,4 V)"| DRV["Ponte H TB6612FNG (STBY em 5V)"]
    MCU -->|"5V regulado"| SENS["Array QTR-8 Digital (IR em 5V)"]
    MCU -->|"5V regulado"| BT["Bluetooth HC-05 (115200 bps)"]

    SENS -->|"8 sinais digitais (S1..S8)"| MCU
    MCU -->|"Controle PD / Fuzzy 5x5 + PWM"| DRV
    DRV --> M1["Motor A - N20 (Esquerdo)"]
    DRV --> M2["Motor B - N20 (Direito)"]

    MCU -->|"UART D1 -> Divisor 1k/2k (3,33 V) -> RXD"| BT
    BT -->|"TXD -> UART D0 (Comandos G/S)"| MCU
    BT <-->|"CSV (tempo,erro,derivada,correcao) + G/S"| PC["Notebook (Python: métricas + gráficos 300 DPI)"]
```

## Subsistemas

### 1. Sensoriamento
- **Módulo:** Array de sensores ópticos **QTR-8 Digital** (8 canais), operando em modo digital com pino `IR` ligado ao `5V`.
- **Lógica validada em bancada:** retorna `1` (`HIGH`) sobre a linha preta e `0` (`LOW`) sobre o fundo branco.
- **Disposição física (vista traseira, esquerda → direita):** `S8 (+24)`, `S7 (+18)`, `S6 (+12)`, `S5 (+6)`, `S4 (-6)`, `S3 (-12)`, `S2 (-18)`, `S1 (-24)`.
- **Estimação do erro:** média aritmética inteira dos pesos ativos (`soma / quantidade`). A escolha de múltiplos de `6` ($\text{MMC}(2,3) = 6$) preserva divisões inteiras exatas quando 2 ou 3 sensores detectam a linha simultaneamente, ampliando 8 canais binários para 15 níveis discretos sem custo de ponto flutuante (`float`).

### 2. Processamento e Controle (Igualdade Experimental)
- **Microcontrolador:** **Arduino Nano** operando sob período de amostragem fixo **`TS_MS = 10 ms` (`100 Hz`)** via `millis()`.
- **Rotinas compartilhadas idênticas nos dois controladores:**
  - `calcularErro()` com pesos simétricos `-24..+24`;
  - Rotina de recuperação de linha perdida (`erro == 999`) por memória do último estado (`ultimoErro`) com prevenção de pico derivativo (`erroAnterior = ultimoErro`);
  - **Velocidade base adaptativa:** $V_{\text{base}} = \text{constrain}(230 - 3{,}0\cdot|e| - 4{,}0\cdot|\Delta e|,\; 130,\; 230)$;
  - Controle remoto de partida (`G`) e parada (`S`) + envio CSV via Bluetooth.
- **Controlador 1 — PD Clássico (`pd_evoluido.ino`):** `Kp = 5.5`, `Kd = 3.0`.
- **Controlador 2 — Fuzzy-PD Mamdani (`fuzzy_mamdani_5x5.ino`):** biblioteca **`eFLL`**, entradas `erro` (`[-24, +24]`) e `variação do erro` (`[-18, +18]`), matriz simétrica **`5×5` (25 regras)**, defuzzificação por centroide com universo de saída estendido (`[-350, +350]`) e ganho de escala de saída **`Gu = 0.50`**.

### 3. Atuação e Mecânica
- **Driver:** Ponte H dupla MOSFET **TB6612FNG** (`STBY` em `5V`), montada em soquete fêmea.
- **Motores:** 2× micromotores DC **N20** (`1000 RPM @ 12 V`).
  - **Motor A (`enA=D9, in1=D7, in2=D8`)** → Roda **Esquerda** (`+` = frente)
  - **Motor B (`enB=D3, in3=D5, in4=D4`)** → Roda **Direita** (`+` = frente)
- **Rodas e chassi:** chassi impresso em 3D, rodas 3D (Bambu Lab) com pneus de **EVA (~3 mm)** e placa fenolite modular `7 cm × 9 cm`.

### 4. Alimentação
- **Baterias:** 2 células Li-ion **18650** em série (**2S**: `7,4 V` nominal / `8,4 V` cheia), alimentando diretamente `VIN` do Arduino Nano e `VM` da TB6612FNG através da chave gangorra e de um **capacitor eletrolítico `100 µF / 16 V`** para filtragem de picos de corrente dos motores.

### 5. Telemetria Sem Fio e Análise de Dados *(Validada em Pista)*
- **Módulo:** **Bluetooth HC-05** configurado permanentemente via comando AT (`AT+UART=115200,0,0`) para **`115200 bps`**, acoplado em soquete fêmea (removível para gravação USB) na UART física (`D0/D1`), com **divisor resistivo `1 kΩ / 2 kΩ` (`3,33 V`)** protegendo o pino `RXD` do HC-05.
- **Recepção e métricas:** script Python [`telemetria/coletar_e_analisar.py`](../telemetria/coletar_e_analisar.py) que controla largada (`G`) e parada (`S`), grava arquivos `.csv` limpos (com filtro anti-glitch), calcula **Tempo de Volta, IAE, MAE, ISE, RMSE, Erro Máximo e Esforço de Controle ($TV_u$)** e exporta gráficos em `300 DPI`.
