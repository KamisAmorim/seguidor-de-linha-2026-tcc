#!/usr/bin/env python3
"""
Coletor de Telemetria Bluetooth (HC-05) e Gerador de Métricas/Gráficos do TCC
Autora: Kamilla Rebeka — IFPA Campus Óbidos (TCC 2026)

Formato esperado da Serial/Bluetooth (115200 bps):
    tempo_ms,erro,derivada,correcao

Exemplos de uso no terminal:
  1) Gravar uma volta do PD via Bluetooth (ex.: porta COM5):
       python coletar_e_analisar.py gravar --porta COM5 --controlador PD --volta 1

  2) Gravar uma volta do Fuzzy:
       python coletar_e_analisar.py gravar --porta COM5 --controlador FUZZY --volta 1

  3) Calcular todas as métricas (IAE, MAE, ISE, RMSE, Erro Máx, TVu) e gerar gráficos:
       python coletar_e_analisar.py analisar
"""

import argparse
import csv
import glob
import math
import os
import statistics
import time


def gravar_telemetria(porta: str, baud: int, controlador: str, volta: int, pasta: str) -> None:
    try:
        import serial
    except ImportError:
        raise SystemExit("Instale o pyserial primeiro: pip install pyserial matplotlib")

    os.makedirs(pasta, exist_ok=True)
    nome_arq = os.path.join(pasta, f"{controlador.upper()}_volta_{volta:02d}.csv")

    print(f"[HC-05] Conectando em {porta} ({baud} bps)...")
    with serial.Serial(porta, baud, timeout=1.0) as ser, open(
        nome_arq, "w", newline="", encoding="utf-8"
    ) as f_csv:
        writer = csv.writer(f_csv)
        writer.writerow(["tempo_ms", "erro", "derivada", "correcao"])

        # Garante que o robo esta parado ao conectar
        ser.write(b"S")
        time.sleep(0.2)
        ser.reset_input_buffer()

        print(f"[CONECTADO] Carrinho parado! Posicione na largada.")
        input(">>> Pressione ENTER para LARGAR o carrinho (envia 'G') e iniciar gravacao... ")
        ser.reset_input_buffer()
        ser.write(b"G")
        print(f"[GRAVANDO] Salvando em: {nome_arq}")
        print(">>> Pressione Ctrl+C na chegada para PARAR o carrinho (envia 'S') e salvar!")

        t0 = None
        amostras = 0
        try:
            while True:
                linha = ser.readline().decode("utf-8", errors="ignore").strip()
                if not linha:
                    continue
                partes = linha.split(",")
                if len(partes) != 4:
                    continue
                try:
                    t_ms = int(partes[0])
                    erro = float(partes[1])
                    deriv = float(partes[2])
                    corr = float(partes[3])
                except ValueError:
                    continue

                if t0 is None:
                    t0 = t_ms
                writer.writerow([t_ms - t0, erro, deriv, corr])
                amostras += 1
        except KeyboardInterrupt:
            ser.write(b"S")
            time.sleep(0.1)
            print(f"\n[PARADO] Comando 'S' enviado! Volta salva com {amostras} amostras em {nome_arq}!")


def calcular_metricas_arquivo(caminho: str) -> dict:
    todos_tempos_s = []
    tempos_s = []
    erros = []
    correcoes = []

    amostras_999 = 0
    eventos_999 = 0
    tempo_999_s = 0.0
    em_perda = False

    with open(caminho, "r", encoding="utf-8") as f_csv:
        reader = csv.DictReader(f_csv)
        ultimo_t = None
        for row in reader:
            t_s = float(row["tempo_ms"]) / 1000.0
            # Filtra eventuais glitches de bit no Bluetooth (salto negativo ou > 5 s)
            if ultimo_t is not None and (t_s <= ultimo_t or (t_s - ultimo_t) > 5.0):
                continue
            dt_real = (t_s - ultimo_t) if ultimo_t is not None else 0.01
            ultimo_t = t_s
            todos_tempos_s.append(t_s)

            e_val = float(row["erro"])
            u_val = float(row["correcao"])

            if int(round(e_val)) == 999:
                amostras_999 += 1
                tempo_999_s += dt_real
                if not em_perda:
                    eventos_999 += 1
                    em_perda = True
                continue

            em_perda = False
            tempos_s.append(t_s)
            erros.append(e_val)
            correcoes.append(u_val)

    n = len(erros)
    if n < 2:
        raise ValueError(f"Arquivo {caminho} possui poucas amostras válidas ({n}).")

    duracao_s = todos_tempos_s[-1] - todos_tempos_s[0]
    dts_todos = [max(todos_tempos_s[k] - todos_tempos_s[k - 1], 0.001) for k in range(1, len(todos_tempos_s))]
    ts_medio = sum(dts_todos) / len(dts_todos)

    # Integrais discretas apenas sobre amostras validas (exclui 999 e evita salto de dt apos 999)
    iae = 0.0
    ise = 0.0
    tv_u = 0.0
    for k in range(1, n):
        dt_k = tempos_s[k] - tempos_s[k - 1]
        if dt_k > 0.05:
            # Cruzou um trecho de perda de linha (999): usa Ts nominal para nao inflar integral
            dt_k = ts_medio
        else:
            dt_k = max(dt_k, 0.001)
            tv_u += abs(correcoes[k] - correcoes[k - 1])
        iae += abs(erros[k]) * dt_k
        ise += (erros[k] ** 2) * dt_k

    mae = sum(abs(e) for e in erros) / n
    rmse = math.sqrt(sum(e ** 2 for e in erros) / n)
    erro_max = max(abs(e) for e in erros)

    return {
        "arquivo": os.path.basename(caminho),
        "amostras": n,
        "ts_ms": ts_medio * 1000.0,
        "tempo_s": duracao_s,
        "IAE": iae,
        "MAE": mae,
        "ISE": ise,
        "RMSE": rmse,
        "ERRO_MAX": erro_max,
        "TV_U": tv_u,
        "EVENTOS_999": float(eventos_999),
        "TEMPO_999_MS": tempo_999_s * 1000.0,
        "serie_t": tempos_s,
        "serie_e": erros,
        "serie_u": correcoes,
    }


def resumir_grupo(nome: str, lista: list) -> None:
    print(f"\n==================== {nome} ({len(lista)} voltas) ====================")
    chaves = ["tempo_s", "ts_ms", "EVENTOS_999", "TEMPO_999_MS", "IAE", "MAE", "ISE", "RMSE", "ERRO_MAX", "TV_U"]
    for ch in chaves:
        vals = [item[ch] for item in lista]
        media = statistics.mean(vals)
        dp = statistics.stdev(vals) if len(vals) > 1 else 0.0
        print(f"  {ch:13s}: {media:10.3f}  (± {dp:.3f})")


def analisar_tudo(pasta_dados: str, pasta_graficos: str) -> None:
    arqs_pd = sorted(glob.glob(os.path.join(pasta_dados, "PD_*.csv")))
    arqs_fz = sorted(glob.glob(os.path.join(pasta_dados, "FUZZY_*.csv")))

    if not arqs_pd and not arqs_fz:
        print(f"Nenhum CSV encontrado em '{pasta_dados}/'.")
        return

    res_pd = [calcular_metricas_arquivo(a) for a in arqs_pd]
    res_fz = [calcular_metricas_arquivo(a) for a in arqs_fz]

    if res_pd:
        resumir_grupo("CONTROLADOR PD", res_pd)
    if res_fz:
        resumir_grupo("CONTROLADOR FUZZY-PD MAMDANI", res_fz)

    if res_pd and res_fz:
        try:
            import matplotlib.pyplot as plt
        except ImportError:
            print("\nInstale matplotlib (pip install matplotlib) para gerar os gráficos PNG.")
            return

        os.makedirs(pasta_graficos, exist_ok=True)
        ex_pd = res_pd[0]
        ex_fz = res_fz[0]

        fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 6), sharex=False)
        ax1.plot(ex_pd["serie_t"], ex_pd["serie_e"], label="PD Clássico", linewidth=1.3)
        ax1.plot(ex_fz["serie_t"], ex_fz["serie_e"], label="Fuzzy-PD Mamdani", linewidth=1.3, alpha=0.85)
        ax1.axhline(0, color="black", linestyle="--", linewidth=0.8)
        ax1.set_ylabel("Erro de Posição")
        ax1.set_title("Comparação Experimental em Pista: Erro Lateral e Sinal de Controle")
        ax1.legend()
        ax1.grid(True, alpha=0.3)

        ax2.plot(ex_pd["serie_t"], ex_pd["serie_u"], label="Correção PD", linewidth=1.2)
        ax2.plot(ex_fz["serie_t"], ex_fz["serie_u"], label="Correção Fuzzy-PD", linewidth=1.2, alpha=0.85)
        ax2.set_xlabel("Tempo (s)")
        ax2.set_ylabel("Sinal de Controle u[k] (PWM)")
        ax2.legend()
        ax2.grid(True, alpha=0.3)

        plt.tight_layout()
        caminho_fig = os.path.join(pasta_graficos, "comparacao_temporal_pd_vs_fuzzy.png")
        plt.savefig(caminho_fig, dpi=300)
        plt.close(fig)
        print(f"\n[GRÁFICO SALVO] {caminho_fig} (300 DPI — pronto para o TCC!)")


def main() -> None:
    parser = argparse.ArgumentParser(description="Telemetria HC-05 e Métricas do TCC")
    sub = parser.add_subparsers(dest="comando", required=True)

    p_grav = sub.add_parser("gravar", help="Grava uma volta via Bluetooth HC-05")
    p_grav.add_argument("--porta", required=True, help="Ex.: COM5 no Windows")
    p_grav.add_argument("--baud", type=int, default=115200)
    p_grav.add_argument("--controlador", choices=["PD", "FUZZY", "pd", "fuzzy"], required=True)
    p_grav.add_argument("--volta", type=int, required=True)
    p_grav.add_argument("--pasta", default="dados")

    p_ana = sub.add_parser("analisar", help="Calcula IAE, ISE, RMSE, TVu e gera gráficos")
    p_ana.add_argument("--pasta", default="dados")
    p_ana.add_argument("--graficos", default="graficos")

    args = parser.parse_args()
    if args.comando == "gravar":
        gravar_telemetria(args.porta, args.baud, args.controlador, args.volta, args.pasta)
    elif args.comando == "analisar":
        analisar_tudo(args.pasta, args.graficos)


if __name__ == "__main__":
    main()
