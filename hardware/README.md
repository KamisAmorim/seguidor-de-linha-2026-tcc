# 🔌 Hardware

Pasta destinada aos arquivos de eletrônica, esquemáticos e mecânica do robô seguidor de linha.

## Esquema de Ligações (Fritzing)

Layout de montagem na placa perfurada (`7 cm × 9 cm`) integrando o **Arduino Nano**, a **Ponte H TB6612FNG**, os **bornes KRE** (alimentação e motores), a **chave liga/desliga** e a barra de pinos do sensor **QTR-8 Digital**:

![Esquema Fritzing da placa de controle](esquema-fritzing.jpg)

## Montagem Física da Placa

| Vista Superior (Componentes) | Vista Inferior (Soldas e Conexões) |
| :---: | :---: |
| ![Placa de controle - frente](../midia/placa-frente.jpg) | ![Placa de controle - verso](../midia/placa-verso-soldas.jpg) |

## Detalhes Construtivos
- **Placa de interligação:** placa perfurada fenolite `7 cm × 9 cm`, com 3 bornes KRE de 2 vias (bateria 2S e motores esquerdo/direito), capacitor eletrolítico de filtragem na alimentação e barra de pinos para o cabo flat do QTR-8.
- **Chave geral:** interruptor gangorra embutido no chassi impresso em 3D.
- **Chassi e rodas:** chassi impresso em 3D *(modelo proprietário)* e rodas 3D para motor N20 revestidas com EVA (~`3 mm`).
- **Mapa de pinos validado:** consulte [`firmware/README.md`](../firmware/README.md).
