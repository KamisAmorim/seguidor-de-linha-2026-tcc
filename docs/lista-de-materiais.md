# 🧾 Lista de Materiais (BOM)

Tabela de componentes eletrônicos, mecânicos e itens planejados para o robô seguidor de linha (TCC 2026).

## Componentes Atuais (Em Uso)

| # | Componente | Modelo / Especificação | Qtd. | Função no Projeto | Custo Estimado (R$) | Observações |
| :-: | :--- | :--- | :-: | :--- | :-: | :--- |
| 1 | Microcontrolador | Arduino Nano | 1 | Processamento e controle (PD / Fuzzy) | — | Serial a `115200 bps` |
| 2 | Sensor de linha | Array QTR-8 Digital (8 canais, genérico) | 1 | Detecção digital da linha preta | — | Pino `IR` ligado ao 5V |
| 3 | Driver de motor | Ponte H TB6612FNG | 1 | Acionamento PWM dos 2 motores | — | Pino `STBY` ligado ao 5V |
| 4 | Motores DC | Micromotor N20 (`1000 RPM @ 12 V` / `~500 RPM @ 6 V`) | 2 | Tração diferencial | — | Operando com bateria 2S (`7,4 V`–`8,4 V`) |
| 5 | Baterias | Células Li-ion 18650 (`3,7 V` nominal / `4,2 V` cheia) | 2 | Alimentação em série (2S: `7,4 V`–`8,4 V`) | — | Ligação em série |
| 6 | Chassi | Estrutura impressa em 3D | 1 | Suporte mecânico do robô | — | Peso a medir; modelo proprietário |
| 7 | Rodas | Rodas impressas em 3D para eixo N20 | 2 | Acoplamento aos motores | — | Modelo obtido na plataforma Bambu Lab |
| 8 | Pneus | EVA grosso (~`3 mm`) | 2 | Aderência à pista | — | Confecção artesanal (espessura a confirmar) |
| 9 | Placa de interligação | Placa montada para circuito/conexões | 1 | Integração entre Nano, TB6612FNG e periféricos | — | Fotos a adicionar em `midia/` |

## Expansão Planejada (TCC)

| # | Componente | Modelo / Especificação | Qtd. | Função no Projeto | Status |
| :-: | :--- | :--- | :-: | :--- | :--- |
| 10 | Módulo Bluetooth | HC-05 | 1 | Telemetria em tempo real (erro, correção, etc.) para geração de gráficos comparativos | 🔜 Planejado |

> 💡 **Dica:** Assim que levantar os valores de compra, peso do chassi e detalhes da regulação de tensão, podemos preencher a coluna de custos e especificações finais para o orçamento do TCC.
