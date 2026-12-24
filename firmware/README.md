# 💻 Firmware

Pasta destinada aos códigos-fonte do robô seguidor de linha.

## Ambiente de Desenvolvimento
- **IDE:** Arduino IDE
- **Placa alvo:** Arduino Nano
- **Comunicação Serial (debug):** `115200 bps`

## Versões Disponíveis

| Pasta / Arquivo | Controlador | Status | Observações |
| :--- | :--- | :--- | :--- |
| [`pd_base/pid_com_kp_e_kd.ino`](pd_base/pid_com_kp_e_kd.ino) | Controlador PD (`Kp` + `Kd`) | 🚧 Base funcional (sujeita a ajustes) | Primeira versão funcional validada; servirá de referência para ajustes e comparação com o controlador Fuzzy. |

---

## Mapa de Pinos (Pinout — Arduino Nano)

### Ponte H — TB6612FNG
- `STBY` ligado diretamente ao **5V**.

| Pino (Arduino Nano) | Sinal | Função |
| :---: | :--- | :--- |
| `D9` | `enA` (PWMA) | Controle de velocidade PWM — Motor A (Direito) |
| `D7` | `in1` (AIN1) | Direção 1 — Motor A (Direito) |
| `D8` | `in2` (AIN2) | Direção 2 — Motor A (Direito) |
| `D3` | `enB` (PWMB) | Controle de velocidade PWM — Motor B (Esquerdo) |
| `D5` | `in3` (BIN1) | Direção 1 — Motor B (Esquerdo) |
| `D4` | `in4` (BIN2) | Direção 2 — Motor B (Esquerdo) |

### Sensor de Linha — QTR-8 Digital
- Pino `IR` (emissores) ligado diretamente ao **5V**.
- Lógica configurada: `LINHA_PRETA = HIGH` *(a confirmar fisicamente na pista/bancada)*.

| Sensor | Pino (Arduino Nano) | Peso no Cálculo do Erro |
| :---: | :---: | :---: |
| `sensor01` | `D2` | `-24` |
| `sensor02` | `A3` | `-18` |
| `sensor03` | `D6` | `-12` |
| `sensor04` | `A1` | `-6` |
| `sensor05` | `A0` | `+6` |
| `sensor06` | `D10` | `+12` |
| `sensor07` | `D11` | `+18` |
| `sensor08` | `D12` | `+24` |

---

## Funcionamento do Controlador PD Atual (`pd_base`)

1. **Leitura e cálculo do erro:** lê os 8 sensores digitais e calcula a média aritmética dos pesos dos sensores que detectam `LINHA_PRETA` (faixa de `-24` a `+24`; quando `sensor04` e `sensor05` detectam juntos, `erro = 0`).
2. **Recuperação de linha perdida:** quando nenhum sensor detecta a linha (`quantidade == 0`), a função retorna `999` e o robô gira sobre o próprio eixo na direção do último erro conhecido (`ultimoErro`) com `velocidadeBusca = 255`.
3. **Lei de controle PD:**
   - `derivada = erro - erroAnterior`
   - `correcao = (Kp * erro) + (Kd * derivada)` com `Kp = 12` e `Kd = 16`
4. **Acionamento diferencial:**
   - `velocidadeA (Direito) = constrain(velocidadeBase - correcao, -255, 255)`
   - `velocidadeB (Esquerdo) = constrain(velocidadeBase + correcao, -255, 255)`
   - Período de loop aproximado: `delay(5)` ms (+ tempo de leitura e envio Serial).
