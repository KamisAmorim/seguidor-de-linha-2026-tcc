# 🔀 Fluxograma Completo — Controlador PD (`pid_com_kp_e_kd.ino`)

Fluxograma do algoritmo implementado em [`firmware/pd_base/pid_com_kp_e_kd.ino`](../firmware/pd_base/pid_com_kp_e_kd.ino), utilizando a convenção física validada em bancada (vista traseira: **Motor A = Esquerdo**, **Motor B = Direito**, **`S8` = Esquerda**, **`S1` = Direita**).

```mermaid
flowchart TD
    INICIO["Ligar Arduino Nano"] --> SETUP["setup(): Serial 115200, configura pinos, parar() e delay(1000)"]
    SETUP --> LOOP["Início do loop()"]

    LOOP --> LER["calcularErro(): lê os 8 sensores QTR-8 (S1..S8)"]
    LER --> VIU{"Algum sensor viu linha preta (HIGH)?"}

    %% Ramo: Linha Perdida
    VIU -->|"Não (erro = 999)"| MEM{"Qual era o ultimoErro?"}
    MEM -->|"ultimoErro > 0 (saiu pela direita)"| B_ESQ["Gira p/ ESQUERDA: Motor A (Esq) = -255, Motor B (Dir) = +255"]
    MEM -->|"ultimoErro < 0 (saiu pela esquerda)"| B_DIR["Gira p/ DIREITA: Motor A (Esq) = +255, Motor B (Dir) = -255"]
    MEM -->|"ultimoErro == 0"| B_PAR["parar(): Motor A = 0, Motor B = 0"]

    B_ESQ --> EVITA["erroAnterior = ultimoErro (evita pico derivativo)"]
    B_DIR --> EVITA
    B_PAR --> EVITA
    EVITA --> DLY1["delay(5) e return"]
    DLY1 --> LOOP

    %% Ramo: Linha Detectada (PD)
    VIU -->|"Sim"| MEDIA["erro = soma dos pesos ativos / quantidade (faixa -24 a +24)"]
    MEDIA --> DERIV["derivada = erro - erroAnterior"]
    DERIV --> PD["correcao = (Kp * erro) + (Kd * derivada) com Kp=12 e Kd=16"]
    PD --> ATUAL["erroAnterior = erro; se erro != 0 atualiza ultimoErro = erro"]
    ATUAL --> VEL["velA (Esq) = 255 - correcao | velB (Dir) = 255 + correcao"]
    VEL --> LIM["constrain(-255 a +255) e mover(velA, velB)"]

    LIM --> RES{"Resultado na pista"}
    RES -->|"erro > 0 (linha na esquerda)"| M_ESQ["Motor A (Esq) reduz, Motor B (Dir) = 255 -> Vira p/ ESQUERDA"]
    RES -->|"erro == 0 (no centro)"| M_RET["Motor A = 255, Motor B = 255 -> Segue RETO"]
    RES -->|"erro < 0 (linha na direita)"| M_DIR["Motor A (Esq) = 255, Motor B (Dir) reduz -> Vira p/ DIREITA"]

    M_ESQ --> SER["Serial.print (erro, derivada, correcao, A, B) e delay(5)"]
    M_RET --> SER
    M_DIR --> SER
    SER --> LOOP
```
