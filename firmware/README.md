# 💻 Firmware

Pasta destinada aos códigos-fonte do robô seguidor de linha.

## Ambiente de Desenvolvimento
- **IDE:** Arduino IDE
- **Placa alvo:** Arduino Nano
- **Comunicação Serial (debug):** `115200 bps`

## Convenção de Referência
Toda a documentação abaixo adota a convenção padrão da robótica: **olhando o robô por trás, no sentido em que ele se desloca para frente** (perspectiva do motorista).

> ⚠️ **Nota sobre o código `pd_base`:** nos comentários originais de `pid_com_kp_e_kd.ino`, os rótulos de direita/esquerda dos motores aparecem invertidos porque foram nomeados inicialmente olhando o robô de frente. Como os sensores também seguem o espelhamento (`S8` à esquerda e `S1` à direita), as duas convenções se cancelam e a lógica de controle funciona corretamente na pista. Os testes de bancada confirmaram o mapeamento físico real descrito abaixo.

## Versões Disponíveis

| Pasta / Arquivo | Controlador / Função | Status | Observações |
| :--- | :--- | :--- | :--- |
| [`pd_base/pid_com_kp_e_kd.ino`](pd_base/pid_com_kp_e_kd.ino) | Controlador PD (`Kp` + `Kd`) | ✅ Validado em bancada (sujeito a ajustes) | Versão inicial funcional; servirá de referência para ajustes finos e comparação com o controlador Fuzzy Mamdani. |
| [`testes/teste_motores/teste_motores.ino`](testes/teste_motores/teste_motores.ino) | Diagnóstico de bancada (motores) | ✅ Pronto para uso | Testa Motor A e Motor B isoladamente (frente/trás) com PWM suave (`120`). |
| [`testes/teste_sensores/teste_sensores.ino`](testes/teste_sensores/teste_sensores.ino) | Diagnóstico de bancada (sensores) | ✅ Pronto para uso | Exibe `S1..S8` e o `Erro` calculado no Monitor Serial (`115200 bps`) com motores desligados. |

---

## Mapa de Pinos Validado (Arduino Nano)

### Ponte H — TB6612FNG
- `STBY` ligado diretamente ao **5V**.
- **Validação de bancada (2026-12-24):** velocidade positiva gira **ambos os motores para frente**.

| Pino (Arduino Nano) | Sinal | Função Física Real (olhando por trás) |
| :---: | :--- | :--- |
| `D9` | `enA` (PWMA) | Controle PWM — **Motor A (Esquerdo)** |
| `D7` | `in1` (AIN1) | Direção 1 (`HIGH` = frente) — **Motor A (Esquerdo)** |
| `D8` | `in2` (AIN2) | Direção 2 (`LOW` = frente) — **Motor A (Esquerdo)** |
| `D3` | `enB` (PWMB) | Controle PWM — **Motor B (Direito)** |
| `D5` | `in3` (BIN1) | Direção 1 (`HIGH` = frente) — **Motor B (Direito)** |
| `D4` | `in4` (BIN2) | Direção 2 (`LOW` = frente) — **Motor B (Direito)** |

### Sensor de Linha — QTR-8 Digital
- Pino `IR` (emissores) ligado diretamente ao **5V**.
- **Validação de bancada (2026-12-24):**
  - Linha preta detectada = **`1` (`HIGH`)**
  - Fundo branco / fora da linha = **`0` (`LOW`)**
  - Ordem física da **esquerda para a direita** (olhando por trás): `S8 → S7 → S6 → S5 → S4 → S3 → S2 → S1`.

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

---

## Funcionamento do Controlador PD Atual (`pd_base`)

1. **Cálculo do erro:** média aritmética dos pesos dos sensores em `HIGH` (faixa de `-24` a `+24`; quando `sensor04` e `sensor05` detectam juntos no centro, `erro = 0`).
2. **Lei de controle PD:**
   - `derivada = erro - erroAnterior`
   - `correcao = (Kp * erro) + (Kd * derivada)` com `Kp = 12` e `Kd = 16`
   - `velocidadeA (Esquerdo) = constrain(255 - correcao, -255, 255)`
   - `velocidadeB (Direito)  = constrain(255 + correcao, -255, 255)`
3. **Comportamento físico validado:**

| Situação do Robô | Onde a Linha Está | Sensores Ativos | Sinal do Erro | Ação nos Motores | Movimento Resultante |
| :--- | :--- | :--- | :---: | :--- | :--- |
| Centralizado | Centro | `S5` e `S4` | `0` | `A = 255`, `B = 255` | Segue reto |
| Desviou para a **direita** | Lado esquerdo do sensor | `S5..S8` | `+` (`+6` a `+24`) | `A` (esq.) reduz, `B` (dir.) = `255` | Corrige virando à **esquerda** |
| Desviou para a **esquerda** | Lado direito do sensor | `S4..S1` | `-` (`-6` a `-24`) | `A` (esq.) = `255`, `B` (dir.) reduz | Corrige virando à **direita** |
| Perdeu a linha | Fora do sensor | Nenhum | `999` | Gira no próprio eixo conforme `ultimoErro` | Busca a linha para o lado em que saiu |

4. **Observação para sintonia futura:** como `velocidadeBase = 255` e `velocidadeMax = 255`, o motor externo da curva fica saturado em `255` e toda a correção ocorre reduzindo (ou invertendo) o motor interno. Além disso, o loop executa com `delay(5)` ms somado ao tempo de escrita no `Serial` (`115200 bps`).
