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
