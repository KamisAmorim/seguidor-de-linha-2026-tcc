# 🧪 Testes e Calibração

Registro dos testes realizados em bancada e em pista, incluindo validação de hardware, calibração dos sensores e sintonia dos controladores (PD e Fuzzy Mamdani).

## Validação de Bancada (2026-12-24)

Referência adotada: **olhando o robô por trás** (perspectiva do motorista).

- **Motores (TB6612FNG, PWM de teste = 120):**
  - **Motor A** (`enA=D9, in1=D7, in2=D8`) = **Esquerdo** — gira para **frente** com velocidade positiva.
  - **Motor B** (`enB=D3, in3=D5, in4=D4`) = **Direito** — gira para **frente** com velocidade positiva.
- **Sensores (QTR-8 Digital, Monitor Serial a `115200 bps`):**
  - **Linha preta:** `1` (`HIGH`) | **Fundo branco / sem linha:** `0` (`LOW`).
  - **Robô centralizado:** `Erro = 0`.
  - **Robô inclinando para a direita** (linha sob o lado esquerdo): detecta `S8` → `Erro` positivo (`+24`).
  - **Robô inclinando para a esquerda** (linha sob o lado direito): detecta `S1` → `Erro` negativo (`-24`).
- **Conclusão:** a malha de controle do `pd_base` está fisicamente coerente em todas as direções (apenas os comentários de esquerda/direita dos motores no código original estavam espelhados por terem sido escritos olhando o robô de frente).

---

## Sintonia do Controlador PD (em Pista)

| Data | Versão do Firmware | Vel. Base | Kp | Ki | Kd | Comportamento Observado | Tempo de Volta |
| :--- | :--- | :-: | :-: | :-: | :-: | :--- | :-: |
| *—* | `pd_base` | `255` | `12` | `0` | `16` | *Aguardando testes cronometrados em pista* | *—* |

## Sintonia do Controlador Fuzzy Mamdani (em Pista)

| Data | Versão do Firmware | Vel. Base | Entradas / Regras | Comportamento Observado | Tempo de Volta |
| :--- | :--- | :-: | :--- | :--- | :-: |
| *—* | *Em planejamento* | *—* | Erro + Variação do erro ($\Delta e$) | *Aguardando implementação e testes* | *—* |

## Problemas Encontrados e Soluções

- **Comentários invertidos no `pd_base`:** motores estavam rotulados com base na vista frontal; mapeamento físico real validado em bancada e documentado na convenção padrão (vista traseira).
