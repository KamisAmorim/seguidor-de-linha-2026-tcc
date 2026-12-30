# 📓 Diário de Bordo

Registro cronológico das atividades, decisões técnicas e avanços do projeto ao longo do desenvolvimento do TCC.

---

## 2026-12-24 — Início da Documentação, Firmware Base e Validação de Bancada
- Criação do repositório `seguidor-de-linha-2026-tcc`, estruturação das pastas e registro do firmware PD inicial (`pd_base`).
- Validação isolada em bancada dos motores (`TB6612FNG`) e dos 8 sensores digitais (`QTR-8`), estabelecendo a convenção traseira padrão (`Motor A = Esquerdo`, `Motor B = Direito`, `S8 = +24`, `S1 = -24`).
- Registro fotográfico do protótipo (`midia/`) e esquema elétrico inicial em Fritzing (`hardware/esquema-fritzing.jpg`).

## 2026-12-25 — Configuração do HC-05 (`115200 bps`) e Validação da Telemetria Python
- Montagem em protoboard do divisor resistivo `5 V → 3,33 V` (1 kΩ + 2 kΩ) para o pino `RXD` do módulo Bluetooth HC-05 (`LITIBA-HC05-02`).
- Acesso ao Modo AT (`38400 bps`) e gravação permanente da taxa de comunicação em **`115200 bps`** (`AT+UART=115200,0,0`).
- Desenvolvimento e teste ponta a ponta do script [`telemetria/coletar_e_analisar.py`](../telemetria/coletar_e_analisar.py) (gravação CSV, cálculo automático de Tempo, IAE, MAE, ISE, RMSE, Erro Máximo e $TV_u$, além de geração de gráficos em `300 DPI`).
- Projeto dos firmwares evoluídos sob igualdade experimental (`TS_MS = 10 ms`, velocidade base adaptativa por $|e|$ e $|\Delta e|$ e controlador Fuzzy-PD Mamdani `5×5` via `eFLL` corrigindo o teto do centroide e a escala da derivada).

## 2026-12-28 — Testes em Pista (Sem HC-05), Esquema Atualizado e Formato Artigo
- Definição junto ao orientador do formato do TCC como **artigo científico**.
- Validação prática em pista (5 voltas) das versões autônomas sem HC-05: PD (`Kp=4.0, Kd=2.0`, média `9,81 ± 0,57 s`) e Fuzzy 5×5 (`Gu=0.35`, média `9,74 ± 0,65 s`).
- Atualização do diagrama Fritzing (`hardware/esquema-fritzing.jpg`) incluindo o soquete de 6 pinos do HC-05, o divisor resistivo `1 kΩ / 2 kΩ` e o capacitor eletrolítico de filtragem `100 µF / 16 V`.

## 2026-12-29 — Soldagem do HC-05, Comando Remoto `G`/`S` e Primeira Comparação Real via Telemetria
- Soldagem do soquete fêmea e divisor do módulo Bluetooth HC-05 na placa fenolite do robô.
- Implementação do protocolo remoto de partida (`G`) e parada (`S`) via Bluetooth no firmware e no coletor Python, garantindo largada sincronizada em `t = 0` e parada imediata na chegada sem desperdício de bateria.
- Adição de filtro anti-glitch no coletor Python para descartar eventuais ruídos isolados de transmissão sem fio.
- Validação real em pista com telemetria (`dt = 10,04 ms` em ambos os controladores) e sintonia final guiada pelos dados:
  - **PD (`Kp=5.5, Kd=3.0`):** `9,02 s`, `IAE = 90,86`, `ISE = 1413,6`, `TV_u = 8.516`.
  - **Fuzzy-PD 5×5 (`Gu=0.50`):** `9,18 s`, **0 perdas de linha**, `IAE = 80,39`, `ISE = 1100,0`, `TV_u = 19.986`.
- **Próximo passo:** realizar a coleta oficial padronizada (5 voltas válidas de cada controlador com baterias carregadas e aferidas) e gerar os gráficos finais para o artigo científico.
