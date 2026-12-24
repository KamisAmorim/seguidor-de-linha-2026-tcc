# 🏗️ Arquitetura do Sistema

Este documento descreve a visão geral da arquitetura de hardware e software do robô seguidor de linha desenvolvido para o TCC (2026).

## Diagrama de Blocos

```mermaid
flowchart LR
    BAT["Bateria / Alimentação"] --> REG["Regulação de Tensão (5V)"]
    REG --> MCU["Arduino Nano"]
    REG --> SENS["Array QTR-8 Digital (IR em 5V)"]
    BAT --> DRV["Ponte H TB6612FNG (STBY em 5V)"]

    SENS -->|"8 sinais digitais (S1..S8)"| MCU
    MCU -->|"Controle PD / Fuzzy + PWM"| DRV
    DRV --> M1["Motor A (Esquerdo)"]
    DRV --> M2["Motor B (Direito)"]
```

## Subsistemas

### 1. Sensoriamento
- **Módulo:** Array de sensores ópticos **QTR-8 Digital** (8 canais), com pino `IR` ligado diretamente ao `5V`.
- **Lógica validada em bancada:** retorna `1` (`HIGH`) sobre a linha preta e `0` (`LOW`) sobre o fundo branco.
- **Disposição física (olhando por trás, esquerda → direita):** `S8 (+24)`, `S7 (+18)`, `S6 (+12)`, `S5 (+6)`, `S4 (-6)`, `S3 (-12)`, `S2 (-18)`, `S1 (-24)`.

### 2. Processamento e Controle
- **Microcontrolador:** **Arduino Nano** (comunicação Serial a `115200 bps` para telemetria/debug).
- **Controlador 1 — PD (Proporcional-Derivativo):** versão base funcional implementada com `Kp = 12`, `Kd = 16`, erro por média ponderada (`-24` a `+24`) e rotina de busca em caso de perda de linha (`erro == 999`).
- **Controlador 2 — Fuzzy Mamdani:** *(em planejamento)* utilizará como entradas o **erro** e a **variação do erro** ($\Delta e$), permitindo comparação direta com o controlador PD no TCC.

### 3. Atuação (Locomoção)
- **Driver:** Ponte H dupla **TB6612FNG** com `STBY` ligado ao `5V`.
- **Tração diferencial (validada em bancada, olhando por trás):**
  - **Motor A (`enA=D9, in1=D7, in2=D8`)** → Roda **Esquerda** (`+` = frente)
  - **Motor B (`enB=D3, in3=D5, in4=D4`)** → Roda **Direita** (`+` = frente)
- **Motores e rodas:** *(a preencher com modelo, RPM e diâmetro das rodas)*

### 4. Alimentação
- *(A preencher com tipo de bateria, tensão nominal, autonomia estimada e regulação de tensão.)*
