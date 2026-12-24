# 🤖 Seguidor de Linha 2026 — TCC

> 🚧 **Status:** Em desenvolvimento — documentação em atualização contínua.

<p align="center">
  <img src="midia/robo-visao-geral.jpg" alt="Robô Seguidor de Linha 2026 - Visão Geral" width="600">
</p>

Repositório dedicado à documentação técnica, desenvolvimento de hardware, firmware, testes e registro de evolução do robô **Seguidor de Linha** desenvolvido para o **TCC (2026)**.

---

## 📋 Sobre o Projeto

- **Título provisório (TCC):** *Análise do Desempenho de Técnicas de Controle Clássico e Inteligente em Robôs Seguidores de Linha*
- **Autora:** Kamilla Rebeka ([@KamisAmorim](https://github.com/KamisAmorim))
- **Instituição:** Instituto Federal do Pará (IFPA) — Campus Óbidos
- **Curso:** Tecnologia em Análise e Desenvolvimento de Sistemas
- **Orientador:** Prof. Me. João Lúcio de Souza Júnior (Mestre em Engenharia Elétrica — PPGEE/UFPA)
- **Objetivo:** Desenvolver e comparar o desempenho de uma técnica de controle clássico (**Controlador PD — Proporcional-Derivativo**) e uma técnica de controle inteligente (**Controlador Fuzzy Mamdani**, baseado em erro e variação do erro) aplicadas a um robô seguidor de linha.
- **Critério de igualdade experimental:** todas as rotinas auxiliares (como recuperação de linha perdida e eventuais ajustes de velocidade base) implementadas em um controlador serão replicadas de forma equivalente no outro, garantindo que a comparação avalie de maneira justa o desempenho de cada estratégia de controle.

---

## 🗂️ Estrutura do Repositório

```text
seguidor-de-linha-2026-tcc/
├── README.md                        # Visão geral do projeto
├── docs/
│   ├── arquitetura.md               # Diagrama de blocos e arquitetura do sistema
│   ├── lista-de-materiais.md        # Lista de componentes (BOM) e custos
│   ├── testes-e-calibracao.md       # Sintonia de controle (PD / Fuzzy) e testes em pista
│   └── diario-de-bordo.md           # Histórico cronológico de avanços e decisões
├── firmware/
│   ├── README.md                    # Pinout e explicação dos controladores
│   └── pd_base/
│       └── pid_com_kp_e_kd.ino      # Código PD inicial funcional (em validação)
├── hardware/
│   └── README.md                    # Esquemáticos elétricos, PCB e modelagem 3D/chassi
└── midia/
    └── README.md                    # Fotos da montagem e vídeos de testes
```

---

## ⚙️ Especificações Técnicas (Resumo)

| Subsist. | Componente / Tecnologia | Detalhes / Observações |
| :--- | :--- | :--- |
| **Microcontrolador** | Arduino Nano | Comunicação Serial a `115200 bps` |
| **Sensores de Linha** | Array QTR-8 Digital (genérico) | 8 canais em modo digital (`IR` ligado ao 5V) |
| **Driver de Motores** | Ponte H TB6612FNG | 2 canais PWM (`STBY` ligado ao 5V), montada em placa própria |
| **Motores** | 2× Micromotores DC N20 | Até `1000 RPM @ 12 V` (~`500 RPM @ 6 V`) |
| **Rodas e Pneus** | Rodas 3D (Bambu Lab / N20) + EVA | Pneus artesanais em EVA grosso (~`3 mm`, a confirmar medição) |
| **Alimentação** | 2× Células Li-ion 18650 em série (2S) | `7,4 V` nominal (`3,7 V` cada) / `8,4 V` carga cheia (`4,2 V` cada) |
| **Chassi / Mecânica** | Chassi impresso em 3D | Peso e dimensões a medir *(modelo 3D não open-source)* |
| **Telemetria *(planejada)*** | Módulo Bluetooth HC-05 | Envio de erro, derivada e correção em tempo real para gráficos do TCC |
| **Algoritmos de Controle** | PD e Fuzzy Mamdani | Comparação de desempenho (tempo de volta + gráficos de resposta) |

---

## ✅ Etapas do Projeto

- [x] Criação do repositório e estrutura inicial da documentação
- [ ] Definição de requisitos e especificações do TCC
- [ ] Seleção e compra/levantamento dos componentes ([Lista de Materiais](docs/lista-de-materiais.md))
- [ ] Projeto elétrico e esquemático ([Hardware](hardware/README.md))
- [ ] Projeto mecânico / chassi ([Hardware](hardware/README.md))
- [ ] Montagem do protótipo
- [ ] Desenvolvimento do firmware e controle ([Firmware](firmware/README.md))
- [ ] Testes em pista e calibração ([Testes e Calibração](docs/testes-e-calibracao.md))
- [ ] Resultados finais e escrita do TCC

---

## 📖 Documentação Detalhada

- [Arquitetura do Sistema](docs/arquitetura.md)
- [Lista de Materiais (BOM)](docs/lista-de-materiais.md)
- [Testes e Calibração](docs/testes-e-calibracao.md)
- [Diário de Bordo](docs/diario-de-bordo.md)
