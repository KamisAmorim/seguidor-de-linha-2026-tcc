# 🤖 Seguidor de Linha 2026 — TCC

> 🚧 **Status:** Em desenvolvimento — documentação em atualização contínua.

Repositório dedicado à documentação técnica, desenvolvimento de hardware, firmware, testes e registro de evolução do robô **Seguidor de Linha** desenvolvido para o **TCC (2026)**.

---

## 📋 Sobre o Projeto

- **Projeto:** Robô Seguidor de Linha (TCC 2026)
- **Autor(a):** Kamilla Rebeka ([@KamisAmorim](https://github.com/KamisAmorim))
- **Instituição / Curso:** *(a definir)*
- **Orientador(a):** *(a definir)*
- **Objetivo:** *(descrever o objetivo geral do TCC e os diferenciais deste seguidor de linha)*

---

## 🗂️ Estrutura do Repositório

```text
seguidor-de-linha-2026-tcc/
├── README.md                    # Visão geral do projeto
├── docs/
│   ├── arquitetura.md           # Diagrama de blocos e arquitetura do sistema
│   ├── lista-de-materiais.md    # Lista de componentes (BOM) e custos
│   ├── testes-e-calibracao.md   # Sintonia de controle (ex.: PID) e testes em pista
│   └── diario-de-bordo.md       # Histórico cronológico de avanços e decisões
├── firmware/
│   └── README.md                # Códigos-fonte, bibliotecas e mapa de pinos
├── hardware/
│   └── README.md                # Esquemáticos elétricos, PCB e modelagem 3D/chassi
└── midia/
    └── README.md                # Fotos da montagem e vídeos de testes
```

---

## ⚙️ Especificações Técnicas (Resumo)

| Subsist. | Componente / Tecnologia | Detalhes / Observações |
| :--- | :--- | :--- |
| **Microcontrolador** | *A definir* | *Ex.: ESP32, Arduino Nano, STM32...* |
| **Sensores de Linha** | *A definir* | *Ex.: Array IR (QTR-8A, TCRT5000...)* |
| **Driver de Motores** | *A definir* | *Ex.: TB6612FNG, L298N, DRV8833...* |
| **Motores** | *A definir* | *Ex.: Micromotores N20 (RPM / redução)* |
| **Alimentação** | *A definir* | *Ex.: Bateria LiPo 2S/3S + regulador* |
| **Chassi / Mecânica** | *A definir* | *Ex.: Impressão 3D, acrílico, fibra...* |
| **Algoritmo de Controle** | *A definir* | *Ex.: Controle PID, leitura de curvas/cruzamentos* |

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
