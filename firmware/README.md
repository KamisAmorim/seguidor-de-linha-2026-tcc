# 💻 Firmware

Pasta destinada aos códigos-fonte do robô seguidor de linha (Arduino Nano / ATmega328P).

## Ambiente de Desenvolvimento
- **IDE:** Arduino IDE
- **Placa alvo:** Arduino Nano
- **Biblioteca Fuzzy:** `eFLL` (*Embedded Fuzzy Logic Library* — `#include <Fuzzy.h>`)
- **Telemetria Bluetooth (HC-05):** UART física (`D0`/`D1`) a `115200 bps` *(desencaixar o HC-05 do soquete ao gravar código via USB)*

## Convenção de Referência
Toda a documentação e os firmwares evoluídos adotam a convenção padrão da robótica: **olhando o robô por trás, no sentido de deslocamento para frente** (`Motor A = Esquerdo`, `Motor B = Direito`, `S8 = +24` na extrema esquerda, `S1 = -24` na extrema direita).

## Versões Disponíveis

| Pasta / Arquivo | Controlador / Função | Status | Observações |
| :--- | :--- | :--- | :--- |
| [`pd_evoluido/pd_evoluido.ino`](pd_evoluido/pd_evoluido.ino) | **PD Oficial (`Kp=5.5, Kd=3.0`) + HC-05** | ✅ Validado em pista | $T_s = 10\text{ ms}$, vel. base adaptativa (`130–230`), partida/parada `G`/`S` e CSV `115200 bps`. |
| [`fuzzy_mamdani_5x5/fuzzy_mamdani_5x5.ino`](fuzzy_mamdani_5x5/fuzzy_mamdani_5x5.ino) | **Fuzzy-PD Mamdani 5×5 (`Gu=0.50`) + HC-05** | ✅ Validado em pista | Biblioteca `eFLL`, 25 regras com reutilização de consequentes na RAM; rotinas auxiliares 100% idênticas ao PD. |
| [`sem_hc05/pd_sem_hc05/pd_sem_hc05.ino`](sem_hc05/pd_sem_hc05/pd_sem_hc05.ino) | PD sem Bluetooth | ✅ Validado em pista | Versão autônoma para testes visuais sem telemetria. |
| [`sem_hc05/fuzzy_sem_hc05/fuzzy_sem_hc05.ino`](sem_hc05/fuzzy_sem_hc05/fuzzy_sem_hc05.ino) | Fuzzy-PD 5×5 sem Bluetooth | ✅ Validado em pista | Versão autônoma para testes visuais sem telemetria. |
| [`pd_base/pid_com_kp_e_kd.ino`](pd_base/pid_com_kp_e_kd.ino) | PD Inicial (Baseline) | 📦 Histórico | Primeira versão funcional com `velocidadeBase = 255` fixa e `delay(5)`. |
| [`testes/teste_motores/teste_motores.ino`](testes/teste_motores/teste_motores.ino) | Diagnóstico de motores | ✅ Pronto | Testa Motor A e Motor B isoladamente com PWM `120`. |
| [`testes/teste_sensores/teste_sensores.ino`](testes/teste_sensores/teste_sensores.ino) | Diagnóstico de sensores | ✅ Pronto | Exibe `S1..S8` e erro calculado no Monitor Serial. |

---

## Mapa de Pinos Validado (Arduino Nano)

### Ponte H — TB6612FNG (`STBY` ligado ao `5V`)
| Pino (Arduino Nano) | Sinal | Função Física Real (vista traseira) |
| :---: | :--- | :--- |
| `D9` | `enA` (PWMA) | Controle PWM — **Motor A (Esquerdo)** |
| `D7` | `in1` (AIN1) | Direção 1 (`HIGH` = frente) — **Motor A (Esquerdo)** |
| `D8` | `in2` (AIN2) | Direção 2 (`LOW` = frente) — **Motor A (Esquerdo)** |
| `D3` | `enB` (PWMB) | Controle PWM — **Motor B (Direito)** |
| `D5` | `in3` (BIN1) | Direção 1 (`HIGH` = frente) — **Motor B (Direito)** |
| `D4` | `in4` (BIN2) | Direção 2 (`LOW` = frente) — **Motor B (Direito)** |

### Telemetria Bluetooth — HC-05 (`115200 bps`)
| Pino (Arduino Nano) | Ligação | Pino no HC-05 | Observação |
| :---: | :--- | :---: | :--- |
| `D0 (RX)` | Direta | `TXD` | Recebe comandos `G` (Go) e `S` (Stop) |
| `D1 (TX)` | Divisor `1 kΩ / 2 kΩ` (`3,33 V`) | `RXD` | Envia CSV `tempo_ms,erro,derivada,correcao` |
| `5V` / `GND` | Alimentação lógica | `VCC` / `GND` | Montado em soquete fêmea removível |

### Sensor de Linha — QTR-8 Digital (`IR` ligado ao `5V`, `HIGH` = linha preta)
| Posição Física (Esq. → Dir.) | Sensor no Código | Pino (Arduino Nano) | Peso |
| :---: | :---: | :---: | :---: |
| Extrema Esquerda | `sensor08` | `D12` | `+24` |
| Esquerda | `sensor07` | `D11` | `+18` |
| Centro-Esquerda | `sensor06` | `D10` | `+12` |
| Centro (esq.) | `sensor05` | `A0` | `+6` |
| Centro (dir.) | `sensor04` | `A1` | `-6` |
| Centro-Direita | `sensor03` | `D6` | `-12` |
| Direita | `sensor02` | `A3` | `-18` |
| Extrema Direita | `sensor01` | `D2` | `-24` |
