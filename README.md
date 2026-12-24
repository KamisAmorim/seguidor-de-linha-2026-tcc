# 🤖 Seguidor de Linha 2026 — TCC

> 🚧 **Status:** Em desenvolvimento — documentação em atualização contínua.

Repositório dedicado à documentação técnica, desenvolvimento de hardware, firmware, testes e registro de evolução do robô **Seguidor de Linha** desenvolvido para o **TCC (2026)**.

---

## 📋 Sobre o Projeto

- **Projeto:** Robô Seguidor de Linha (TCC 2026)
- **Autor(a):** Kamilla Rebeka ([@KamisAmorim](https://github.com/KamisAmorim))
- **Instituição / Curso:** *(a definir)*
- **Orientador(a):** *(a definir)*
- **Objetivo:** Desenvolver e comparar o desempenho de dois controladores em um robô seguidor de linha: **Controlador PD** (Proporcional-Derivativo) e **Controlador Fuzzy Mamdani** (baseado em erro e variação do erro).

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
| **Sensores de Linha** | Array QTR-8 Digital | 8 sensores digitais (`IR` ligado ao 5V) |
| **Driver de Motores** | Ponte H TB6612FNG | 2 canais PWM (`STBY` ligado ao 5V) |
| **Motores** | *A definir* | *Modelo, tensão e redução (RPM)* |
| **Alimentação** | *A definir* | *Tipo de bateria e regulação* |
| **Chassi / Mecânica** | *A definir* | *Material, peso e dimensões* |
| **Algoritmos de Controle** | PD e Fuzzy Mamdani | Comparação de desempenho no TCC |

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
