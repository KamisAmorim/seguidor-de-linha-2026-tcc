# 🧾 Lista de Materiais (BOM)

Tabela de componentes eletrônicos e mecânicos utilizados na montagem modular do robô seguidor de linha (TCC 2026).

## Componentes em Uso no Protótipo

| # | Componente | Modelo / Especificação | Qtd. | Função no Projeto | Custo Estimado (R$) | Observações |
| :-: | :--- | :--- | :-: | :--- | :-: | :--- |
| 1 | Microcontrolador | Arduino Nano (ATmega328P) | 1 | Processamento e controle (PD / Fuzzy 5×5) | — | Montado em soquete fêmea; UART `115200 bps` |
| 2 | Sensor de linha | Array QTR-8 Digital (8 canais, genérico) | 1 | Detecção digital da linha preta | — | Pino `IR` ligado ao `5V` |
| 3 | Driver de motor | Ponte H TB6612FNG (MOSFET) | 1 | Acionamento PWM dos 2 motores | — | Pino `STBY` no `5V`; montada em soquete fêmea |
| 4 | Motores DC | Micromotor N20 (`1000 RPM @ 12 V`) | 2 | Tração diferencial | ~120,00 *(par)* | Operando em 2S (`7,4 V`–`8,4 V`) |
| 5 | Baterias | Células Li-ion 18650 (`3,7 V` nom. / `4,2 V` cheia) | 2 | Alimentação em série (2S: `7,4 V`–`8,4 V`) | — | Ligação em série |
| 6 | Módulo Bluetooth | HC-05 (UART SPP) | 1 | Telemetria em tempo real (`115200 bps`) e controle `G`/`S` | — | Montado em soquete fêmea de 6 pinos |
| 7 | Capacitor eletrolítico | `100 µF / 16 V` | 1 | Filtragem de picos de corrente no barramento `VM`/`VIN` | — | Evita reinicialização do Nano/HC-05 em curvas |
| 8 | Resistores (divisor) | `1 kΩ` e `2 kΩ` *(ou 3× `1 kΩ`)* | 2 *(ou 3)* | Divisor resistivo `5 V → 3,33 V` no `RXD` do HC-05 | — | Proteção lógica do transceptor Bluetooth |
| 9 | Chassi | Estrutura impressa em 3D | 1 | Suporte mecânico do robô | — | Modelo 3D proprietário |
| 10 | Rodas e pneus | Rodas 3D (Bambu Lab / N20) + EVA (~`3 mm`) | 2 | Acoplamento aos motores e aderência à pista | — | Pneus artesanais em EVA |
| 11 | Placa e conectores | Placa perfurada fenolite `7 cm × 9 cm` + soquetes fêmea + bornes KRE + chave gangorra | 1 conj. | Interligação modular entre todos os subsistemas | — | Módulos ativos 100% removíveis |

> 💡 **Nota:** Os valores unitários exatos de mercado/nota fiscal serão preenchidos na revisão final do orçamento para a seção de Materiais e Métodos do artigo.
