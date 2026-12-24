# 🏗️ Arquitetura do Sistema

Este documento descreve a visão geral da arquitetura de hardware e software do robô seguidor de linha desenvolvido para o TCC (2026).

## Diagrama de Blocos

```mermaid
flowchart LR
    BAT["2x Li-ion 18650 em série (7,4 V - 8,4 V)"] --> REG["Alimentação 5V"]
    REG --> MCU["Arduino Nano"]
    REG --> SENS["Array QTR-8 Digital (IR em 5V)"]
    BAT --> DRV["Ponte H TB6612FNG (STBY em 5V)"]

    SENS -->|"8 sinais digitais (S1..S8)"| MCU
    MCU -->|"Controle PD / Fuzzy + PWM"| DRV
    DRV --> M1["Motor A - N20 (Esquerdo)"]
    DRV --> M2["Motor B - N20 (Direito)"]

    MCU -.->|"Telemetria futura (erro, correção)"| BT["Bluetooth HC-05 (planejado)"]
    BT -.->|"Dados para gráficos"| PC["Computador / Análise TCC"]
```

## Subsistemas

### 1. Sensoriamento
- **Módulo:** Array de sensores ópticos **QTR-8 Digital** (versão genérica de 8 canais), operando em modo digital, com pino `IR` ligado diretamente ao `5V`.
- **Lógica validada em bancada:** retorna `1` (`HIGH`) sobre a linha preta e `0` (`LOW`) sobre o fundo branco.
- **Disposição física (olhando por trás, esquerda → direita):** `S8 (+24)`, `S7 (+18)`, `S6 (+12)`, `S5 (+6)`, `S4 (-6)`, `S3 (-12)`, `S2 (-18)`, `S1 (-24)`.

### 2. Processamento e Controle
- **Microcontrolador:** **Arduino Nano** (comunicação Serial a `115200 bps` para debug).
- **Controlador 1 — PD (Proporcional-Derivativo):** versão base funcional implementada com `Kp = 12`, `Kd = 16`, erro por média ponderada (`-24` a `+24`) e rotina de busca em caso de perda de linha (`erro == 999`).
- **Controlador 2 — Fuzzy Mamdani:** *(em planejamento)* utilizará como entradas o **erro** e a **variação do erro** ($\Delta e$), permitindo comparação direta com o controlador PD no TCC.

### 3. Atuação e Mecânica
- **Driver:** Ponte H dupla **TB6612FNG** com `STBY` ligado ao `5V`.
- **Motores:** 2× micromotores DC **N20** (`1000 RPM @ 12 V`, equivalente a ~`500 RPM @ 6 V`).
  - **Motor A (`enA=D9, in1=D7, in2=D8`)** → Roda **Esquerda** (`+` = frente)
  - **Motor B (`enB=D3, in3=D5, in4=D4`)** → Roda **Direita** (`+` = frente)
- **Rodas e pneus:** rodas impressas em 3D (modelo para eixo N20 obtido na plataforma Bambu Lab) revestidas com pneus artesanais de **EVA grosso (~3 mm)**.
- **Chassi:** estrutura impressa em 3D *(peso e dimensões a medir; modelo 3D proprietário)*.

### 4. Alimentação
- **Banco de baterias:** 2 células de íon-lítio **18650** ligadas em série (**2S**), fornecendo **`7,4 V` nominais** (`3,7 V` por célula) e até **`8,4 V` com carga cheia** (`4,2 V` por célula).

### 5. Telemetria e Análise de Dados *(Planejado)*
- **Módulo:** **Bluetooth HC-05** conectado ao Arduino Nano.
- **Objetivo no TCC:** transmitir dados em tempo real durante as corridas (como `erro`, `derivada` e `correcao`) para gerar **gráficos de comportamento dinâmico** do robô, complementando a análise de tempo de volta (cronômetro) na comparação entre o controlador PD e o Fuzzy Mamdani.
