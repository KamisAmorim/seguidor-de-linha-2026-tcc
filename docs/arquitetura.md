# 🏗️ Arquitetura do Sistema

Este documento descreve a visão geral da arquitetura de hardware e software do robô seguidor de linha.

## Diagrama de Blocos

```mermaid
flowchart LR
    BAT["Bateria / Alimentação"] --> REG["Regulação de Tensão"]
    REG --> MCU["Microcontrolador"]
    REG --> SENS["Array de Sensores"]
    BAT --> DRV["Driver de Motores"]

    SENS -->|"Leitura da pista"| MCU
    MCU -->|"Controle (ex.: PID / PWM)"| DRV
    DRV --> M1["Motor Esquerdo"]
    DRV --> M2["Motor Direito"]
```

## Subsistemas

### 1. Sensoriamento
- *Descrever quantidade de sensores, tipo (analógico/digital), espaçamento e altura em relação à pista.*

### 2. Processamento e Controle
- *Descrever o microcontrolador escolhido, frequência do loop de controle e estratégia (PID, máquina de estados, detecção de curvas/marcadores).*

### 3. Atuação (Locomoção)
- *Descrever driver de motores, motores, rodas/pneus e relação de redução.*

### 4. Alimentação
- *Descrever bateria, autonomia estimada, reguladores de tensão e proteções.*
