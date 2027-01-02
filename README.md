# 🤖 Seguidor de Linha 2026 — TCC

> ✅ **Status:** Coleta experimental oficial concluída (`n = 5` voltas válidas PD + `n = 5` voltas válidas Fuzzy-PD 5×5 em pista de `7,69 m`, telemetria HC-05 a `100 Hz` e gráficos 300 DPI validados).

<p align="center">
  <img src="midia/robo-visao-geral.jpg" alt="Robô Seguidor de Linha 2026 - Visão Geral" width="600">
</p>

Repositório dedicado à documentação técnica, desenvolvimento de hardware, firmware, telemetria sem fio e registro de evolução do robô **Seguidor de Linha** desenvolvido para o **TCC (2026)** em formato de artigo científico.

---

## 📋 Sobre o Projeto

- **Título provisório (TCC):** *Análise do Desempenho de Técnicas de Controle Clássico e Inteligente em Robôs Seguidores de Linha*
- **Autora:** Kamilla Rebeka ([@KamisAmorim](https://github.com/KamisAmorim))
- **Instituição:** Instituto Federal do Pará (IFPA) — Campus Óbidos
- **Curso:** Tecnologia em Análise e Desenvolvimento de Sistemas
- **Orientador:** Prof. Me. João Lúcio de Souza Júnior (Mestre em Engenharia Elétrica — PPGEE/UFPA)
- **Objetivo:** Desenvolver e comparar o desempenho de uma técnica de controle clássico (**Controlador PD — Proporcional-Derivativo**) e uma técnica de controle inteligente (**Controlador Fuzzy-PD Mamdani 5×5 via `eFLL`**), avaliados por tempo de volta, gráficos de resposta temporal e métricas quantitativas (IAE, MAE, ISE, RMSE e esforço de controle $TV_u$) coletadas via telemetria Bluetooth.
- **Critério de igualdade experimental:** ambos os controladores compartilham exatamente o mesmo período de amostragem fixo ($T_s = 10\text{ ms}$ / $100\text{ Hz}$), o mesmo cálculo de erro por média ponderada em array digital, a mesma rotina de recuperação de linha (`999`) com proteção contra pico derivativo, a mesma modulação adaptativa de velocidade base e o mesmo protocolo de partida/parada (`G`/`S`) e telemetria CSV.

---

## 🗂️ Estrutura do Repositório

```text
seguidor-de-linha-2026-tcc/
├── README.md                                  # Visão geral do projeto
├── docs/
│   ├── arquitetura.md                         # Diagrama de blocos e arquitetura do sistema
│   ├── lista-de-materiais.md                  # Lista de componentes (BOM)
│   ├── testes-e-calibracao.md                 # Sintonia de controle (PD / Fuzzy) e validações em pista
│   ├── fluxograma-pd.md                       # Fluxograma do controlador PD base
│   └── diario-de-bordo.md                     # Histórico cronológico de avanços e decisões
├── firmware/
│   ├── README.md                              # Pinout validado e descrição de cada firmware
│   ├── pd_evoluido/pd_evoluido.ino            # Controlador PD oficial (Kp=5.5, Kd=3.0, HC-05 + G/S)
│   ├── fuzzy_mamdani_5x5/fuzzy_mamdani_5x5.ino # Controlador Fuzzy-PD 5×5 oficial (Gu=0.50, HC-05 + G/S)
│   ├── sem_hc05/                              # Versões autônomas sem Bluetooth (teste visual)
│   ├── pd_base/pid_com_kp_e_kd.ino            # Versão histórica inicial (baseline)
│   └── testes/                                # Códigos de diagnóstico isolado de motores e sensores
├── telemetria/
│   ├── README.md                              # Guia de pareamento do HC-05 e execução da análise
│   └── coletar_e_analisar.py                  # Grava CSV via Bluetooth, calcula métricas e plota gráficos 300 DPI
├── hardware/
│   ├── README.md                              # Montagem modular, esquema Fritzing e detalhes da placa
│   └── esquema-fritzing.jpg                   # Diagrama atualizado (Nano, TB6612FNG, QTR-8, HC-05 e capacitor)
└── midia/
    └── README.md                              # Fotos da montagem do robô e da placa
```

---

## ⚙️ Especificações Técnicas (Resumo)

| Subsist. | Componente / Tecnologia | Detalhes / Observações |
| :--- | :--- | :--- |
| **Microcontrolador** | Arduino Nano (ATmega328P) | Montado em soquete fêmea; UART física a `115200 bps` |
| **Sensores de Linha** | Array QTR-8 Digital (genérico) | 8 canais digitais (`IR` em 5V), pesos simétricos `-24` a `+24` (múltiplos de 6) |
| **Driver de Motores** | Ponte H TB6612FNG | 2 canais PWM MOSFET (`STBY` em 5V), montada em soquete fêmea |
| **Motores** | 2× Micromotores DC N20 | `1000 RPM @ 12 V` (~`500 RPM @ 6 V`), tração diferencial |
| **Rodas e Pneus** | Rodas 3D (Bambu Lab / N20) + EVA | Pneus artesanais em EVA grosso (~`3 mm`) |
| **Alimentação** | 2× Células Li-ion 18650 em série (2S) | `7,4 V` nominal / `8,4 V` cheia + capacitor eletrolítico `100 µF / 16 V` |
| **Chassi / Mecânica** | Chassi impresso em 3D | Modelo 3D proprietário; placa perfurada fenolite `7 cm × 9 cm` |
| **Telemetria *(validada)*** | Módulo Bluetooth HC-05 (`115200 bps`) | Ligado à UART física (`D0/D1`) em soquete fêmea + divisor `1 kΩ / 2 kΩ` (`3,33 V`) |
| **Algoritmos de Controle** | PD (`Kp=5.5, Kd=3.0`) e Fuzzy-PD 5×5 (`Gu=0.50`) | $T_s = 10\text{ ms}$, vel. base adaptativa (`130–230`), comando remoto `G`/`S` |

---

## ✅ Etapas do Projeto

- [x] Criação do repositório e estrutura inicial da documentação
- [x] Definição de requisitos, métricas e formato de artigo científico do TCC
- [x] Montagem modular do hardware (Nano, TB6612FNG, QTR-8, capacitor `100 µF / 16 V`)
- [x] Desenvolvimento e sintonia dos controladores PD e Fuzzy-PD Mamdani 5×5 (`eFLL`)
- [x] Integração e validação em pista da telemetria Bluetooth HC-05 (`115200 bps`, `dt = 10,04 ms`) + script Python
- [x] Coleta oficial padronizada (5 voltas válidas PD + 5 voltas válidas Fuzzy-PD em pista de `7,69 m` / faixa `25 mm` com baterias equiparadas `~8,1 V`)
- [x] Geração dos gráficos finais em `300 DPI` e consolidação do artigo científico do TCC (ABNT NBR 6022)

---

## 📖 Documentação Detalhada

- [Arquitetura do Sistema](docs/arquitetura.md)
- [Lista de Materiais (BOM)](docs/lista-de-materiais.md)
- [Testes e Calibração](docs/testes-e-calibracao.md)
- [Diário de Bordo](docs/diario-de-bordo.md)
- [Firmware e Pinout](firmware/README.md)
- [Telemetria Bluetooth e Python](telemetria/README.md)
