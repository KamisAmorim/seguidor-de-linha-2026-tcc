# 📡 Telemetria Bluetooth HC-05 + Cálculo Automático das Métricas do TCC

## 1. Como ligar o HC-05 na placa do Arduino Nano (com teu professor)
1. **Antes de usar na pista**, configure o HC-05 uma única vez via comandos AT para `115200 bps`:
   ```text
   AT+UART=115200,0,0
   ```
2. **Na placa fenolite (`7×9 cm`):** solde uma **barra de soquete fêmea de 4 pinos** (para poder tirar o HC-05 quando for plugar o cabo USB do Arduino!) ligada assim:
   - `VCC` do HC-05 → `5V` do Arduino Nano
   - `GND` do HC-05 → `GND` comum
   - `TXD` do HC-05 → `D0 (RX)` do Arduino Nano (direto)
   - `RXD` do HC-05 → divisor resistivo de `5 V` para `3,3 V` vindo do `D1 (TX)` do Nano (`D1 --[1 kΩ]--+-- RXD_HC05` e `+--[2 kΩ]-- GND`).

## 2. Como gravar as corridas no Notebook
1. Pareie o `HC-05` no Bluetooth do Windows (senha padrão `1234` ou `0000`) e veja no *Gerenciador de Dispositivos → Portas (COM e LPT)* qual porta `COM` de saída ele criou (ex.: `COM5`).
2. Instale as bibliotecas no Python:
   ```powershell
   pip install pyserial matplotlib
   ```
3. Grave cada volta (ex.: 5 voltas do PD e 5 voltas do Fuzzy):
   ```powershell
   python coletar_e_analisar.py gravar --porta COM5 --controlador PD --volta 1
   python coletar_e_analisar.py gravar --porta COM5 --controlador FUZZY --volta 1
   ```
   *(Aperte `Ctrl+C` quando o carrinho cruzar a linha de chegada!)*

## 3. Como gerar a tabela de métricas e os gráficos (300 DPI)
```powershell
python coletar_e_analisar.py analisar
```
O script calcula automaticamente **média ± desvio padrão** de **Tempo, IAE, MAE, ISE, RMSE, Erro Máximo e Esforço de Controle ($TV_u$)** e salva o gráfico comparativo em `graficos/comparacao_temporal_pd_vs_fuzzy.png`!
