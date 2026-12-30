# 🧪 Testes e Calibração

Registro dos testes em bancada e em pista, abrangendo validação de hardware, sintonia dos controladores (**PD** e **Fuzzy-PD Mamdani 5×5**) e validação da telemetria Bluetooth HC-05.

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

## 2. Testes Preliminares em Pista SEM HC-05 (2026-12-28)

Com período fixo `TS_MS = 10 ms` e velocidade base adaptativa (`velBaseMax = 230`, `velBaseMin = 130`, `Kve = 3.0`, `Kvd = 4.0`):

| Controlador | Parâmetros | Voltas Cronometradas (s) | Média ± DP | Melhor Volta | Observação |
| :--- | :--- | :--- | :---: | :---: | :--- |
| **PD** (`pd_sem_hc05`) | `Kp = 4.0`, `Kd = 2.0` | `10,81` \| `9,55` \| `9,45` \| `9,60` \| `9,62` | `9,81 ± 0,57 s` | `9,45 s` | 5/5 voltas completadas, alta repetibilidade |
| **Fuzzy-PD 5×5** (`fuzzy_sem_hc05`) | `Gu = 0.35` | `10,35` \| `9,19` \| `10,52` \| `9,14` \| `9,48` | `9,74 ± 0,65 s` | `9,14 s` | 5/5 voltas completadas, reta muito suave |

---

## 3. Sintonia Guiada por Telemetria Bluetooth HC-05 (2026-12-29)

Após soldagem do soquete do HC-05 (`115200 bps`) e implementação do controle remoto de partida/parada (`G`/`S`), os dados de telemetria (`dt` médio cravado em **`10,04 ms`**) permitiram diagnosticar a saturação nas curvas fechadas e refinar os ganhos finais:

| Ensaio | Controlador e Parâmetros | Tempo | Perdas de linha (`999`) | IAE | MAE | ISE | RMSE | Esforço ($TV_u$) | Correção Máx. |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| Preliminar | PD (`Kp=4.0, Kd=2.0`) | `24,62 s` | `17` | `310,25` | `11,27` | `5839,1` | `14,17` | `13.058` | `±132` |
| **Validado** | **PD (`Kp=5.5, Kd=3.0`)** | **`9,02 s`** | `1` (`80 ms`) | `90,86` | `9,95` | `1413,6` | `12,38` | **`8.516`** | `±141` |
| Preliminar | Fuzzy 5×5 (`Gu=0.35`) | `10,39 s` | `5` | `124,22` | `10,41` | `2226,5` | `12,95` | `13.615` | `±96` |
| **Validado** | **Fuzzy 5×5 (`Gu=0.50`)** | **`9,18 s`** | **`0` (ZERO)** | **`80,39`** | **`8,75`** | **`1100,0`** | **`10,94`** | `19.986` | `±138` |

### Principais Achados da Validação com Telemetria
1. **Determinismo temporal comprovado:** a telemetria CSV enxuta (`~15 bytes @ 115200 bps`) manteve `dt = 10,04 ms` em ambos os controladores, sem introduzir atraso na malha.
2. **Critério físico de sintonia:** com `velBaseMin = 130` em curvas fechadas, correções máximas abaixo de `~100` (`Kp=4.0` ou `Gu=0.35`) impediam a frenagem efetiva da roda interna. O ajuste para `~±140` (`Kp=5.5, Kd=3.0` no PD e `Gu=0.50` no Fuzzy) eliminou as perdas de linha.
3. ***Trade-off* observado:** o **Fuzzy-PD 5×5** apresentou menor erro acumulado (**-11,5% IAE**), menor erro em curvas (**-22,2% ISE**) e **0 perdas de linha**, enquanto o **PD** obteve tempo equivalente (`9,02 s` vs. `9,18 s`) com **menos da metade do esforço de controle ($TV_u$)**.

---

## 4. Coleta Oficial para o Artigo *(Próxima Etapa)*
- Executar 5 voltas válidas consecutivas de cada controlador (`PD` e `Fuzzy-PD 5×5`) com o mesmo par de células 18650 recarregadas e tensão aferida em multímetro antes de cada bloco, para compor a tabela estatística final (média ± desvio padrão) e os gráficos em `300 DPI`.
