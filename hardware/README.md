# 🔌 Hardware

Pasta destinada aos arquivos de eletrônica, esquemáticos e mecânica do robô seguidor de linha.

## Esquema de Ligações Atualizado (Fritzing)

Diagrama esquemático de interligações na placa perfurada (`7 cm × 9 cm`) integrando o **Arduino Nano**, a **Ponte H TB6612FNG**, o **soquete do módulo Bluetooth HC-05** (com divisor resistivo `1 kΩ / 2 kΩ` → `3,33 V`), o **capacitor eletrolítico `100 µF / 16 V`** no barramento de alimentação (`7,4–8,4 V`), os **bornes KRE**, a **chave gangorra** e a barra de pinos do sensor **QTR-8 Digital**:

![Esquema Fritzing atualizado da placa de controle](esquema-fritzing.jpg)

## Montagem Física da Placa

| Vista Superior (Componentes) | Vista Inferior (Soldas e Conexões) |
| :---: | :---: |
| ![Placa de controle - frente](../midia/placa-frente.jpg) | ![Placa de controle - verso](../midia/placa-verso-soldas.jpg) |

## Detalhes Construtivos
- **Arquitetura modular:** todos os módulos ativos (**Arduino Nano**, **TB6612FNG** e **HC-05**) são montados sobre barramentos de soquetes fêmea soldados à placa fenolite `7 cm × 9 cm`, facilitando manutenção, remoção do HC-05 durante gravações USB e reaproveitamento dos componentes.
- **Filtragem de alimentação:** capacitor eletrolítico **`100 µF / 16 V`** em paralelo no barramento `VM`/`VIN` (`7,4–8,4 V`) próximo à ponte H para absorver picos de corrente dos motores N20 e evitar reinicializações.
- **Proteção lógica UART:** divisor de tensão `1 kΩ / 2 kΩ` (`3,33 V`) entre o `TX1` (`5 V`) do Arduino Nano e o `RXD` (`3,3 V`) do HC-05.
- **Chassi e rodas:** chassi impresso em 3D *(modelo proprietário)* e rodas 3D para motor N20 revestidas com EVA (~`3 mm`).
- **Mapa de pinos validado:** consulte [`firmware/README.md`](../firmware/README.md).
