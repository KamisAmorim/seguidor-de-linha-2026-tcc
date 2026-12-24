# 📓 Diário de Bordo

Registro cronológico das atividades, decisões técnicas e avanços do projeto ao longo do desenvolvimento do TCC.

---

## 2026-12-24 — Início da Documentação
- Criação do repositório `seguidor-de-linha-2026-tcc` no GitHub.
- Estruturação inicial das pastas (`docs/`, `firmware/`, `hardware/`, `midia/`) e dos arquivos base de documentação.
- **Próximos passos:** preencher informações do TCC (objetivo, curso, orientador), definir os componentes principais e iniciar o registro de hardware e firmware.

## 2026-12-24 — Adição do Firmware PD Base
- Adicionado o código funcional inicial do controlador PD em [`firmware/pd_base/pid_com_kp_e_kd.ino`](../firmware/pd_base/pid_com_kp_e_kd.ino).
- Documentados pinout do Arduino Nano, Ponte H TB6612FNG, sensor QTR-8 Digital e parâmetros atuais (`Kp = 12`, `Kd = 16`, `velocidadeBase = 255`).
- **Próximo passo:** validar na bancada a correspondência física de motores (direito/esquerdo) e ordem dos 8 sensores, além de registrar detalhes mecânicos e de alimentação.

## 2026-12-24 — Validação de Bancada (Motores e Sensores)
- Executados testes isolados de bancada para motores (`TB6612FNG`) e sensores (`QTR-8 Digital`).
- Confirmado (olhando o robô por trás): **Motor A = Esquerdo** (frente no positivo), **Motor B = Direito** (frente no positivo), **S8 na extrema esquerda (`+24`)** e **S1 na extrema direita (`-24`)**, com `HIGH (1)` na linha preta e `LOW (0)` no fundo branco.
- Validado que a lei de controle do `pd_base` é 100% coerente fisicamente; apenas os comentários originais de direita/esquerda dos motores estavam espelhados pela referência frontal.
- Documentação atualizada em `firmware/README.md`, `docs/arquitetura.md` e `docs/testes-e-calibracao.md`.

## 2026-12-24 — Levantamento de Hardware e Planejamento de Telemetria
- Registrados os componentes reais do robô em `README.md`, `docs/lista-de-materiais.md` e `docs/arquitetura.md`:
  - **Motores:** 2× micromotores N20 (`1000 RPM @ 12 V` / `~500 RPM @ 6 V`).
  - **Alimentação:** 2× baterias Li-ion 18650 em série (`7,4 V` nominal / `8,4 V` carga cheia).
  - **Mecânica:** chassi impresso em 3D (modelo proprietário), rodas 3D (Bambu Lab) e pneus artesanais em EVA (~`3 mm`).
  - **Sensores:** QTR-8 Digital genérico (8 canais).
- Definido o plano de telemetria futura com **Bluetooth HC-05** para coleta de dados em pista e geração de gráficos comparativos (PD vs. Fuzzy Mamdani).

## 2026-12-24 — Fechamento da Documentação Inicial do TCC
- Atualizados os dados institucionais no `README.md`: IFPA — Campus Óbidos, curso de Tecnologia em Análise e Desenvolvimento de Sistemas, orientação do Prof. Me. João Lúcio de Souza Júnior (PPGEE/UFPA) e título provisório (*Análise do Desempenho de Técnicas de Controle Clássico e Inteligente em Robôs Seguidores de Linha*).
- Registrado o critério de igualdade experimental: qualquer rotina auxiliar (ex.: recuperação de linha perdida, eventual ajuste adaptativo de velocidade) adicionada a um controlador será replicada no outro.
- **Próximos passos (próxima semana em pista):**
  - Padronizar a convenção de esquerda/direita no código (vista traseira).
  - Avaliar ajuste de `velocidadeBase` para evitar saturação em `255` e testar ideia de velocidade adaptativa conforme a derivada.
  - Definir pesos e métricas finais com base na fundamentação teórica / trabalhos relacionados.
  - Adicionar fotos do carrinho e da placa em `midia/`.

## 2026-12-24 — Adição de Fotos e Esquema Fritzing
- Adicionadas fotos do protótipo montado em `midia/` (`robo-visao-geral.jpg`, `placa-frente.jpg`, `placa-verso-soldas.jpg`) e o esquema elétrico/layout em `hardware/esquema-fritzing.jpg`.
- Atualizados `README.md`, `hardware/README.md` e `midia/README.md` com as imagens e detalhes da placa perfurada (`7 cm × 9 cm`, bornes KRE, capacitor e chave gangorra).
