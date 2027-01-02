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
        "pct_centro": 100.0 * sum(1 for e in erros if abs(e) <= 6) / n,
        "pct_medio": 100.0 * sum(1 for e in erros if 6 < abs(e) <= 12) / n,
        "pct_borda": 100.0 * sum(1 for e in erros if abs(e) > 12) / n,
        "pct_999": 100.0 * amostras_999 / max(len(todos_tempos_s), 1),
        "serie_t": tempos_s,
        "serie_e": erros,
        "serie_u": correcoes,
    }


def _pertinencia_trap(x: float, a: float, b: float, c: float, d: float) -> float:
    if x <= a or x >= d:
        if (x == a and a == b) or (x == d and c == d):
            return 1.0
        return 0.0
    if b <= x <= c:
        return 1.0
    if a < x < b:
        return (x - a) / (b - a)
    return (d - x) / (d - c)


def _avaliar_fuzzy_5x5(erro: float, de: float, gu: float = 0.50) -> float:
    """Reproduz exatamente a inferencia Mamdani 5x5 + centroide do firmware eFLL."""
    sets_e = [
        (-24, -24, -18, -10),
        (-18, -10, -10, 0),
        (-8, 0, 0, 8),
        (0, 10, 10, 18),
        (10, 18, 24, 24),
    ]
    sets_de = [
        (-18, -18, -12, -6),
        (-12, -6, -6, 0),
        (-5, 0, 0, 5),
        (0, 6, 6, 12),
        (6, 12, 18, 18),
    ]
    sets_u = [
        (-350, -350, -255, -160),
        (-200, -110, -110, -20),
        (-65, 0, 0, 65),
        (20, 110, 110, 200),
        (160, 255, 350, 350),
    ]
    tabela = [
        [0, 0, 0, 1, 2],
        [0, 0, 1, 2, 3],
        [0, 1, 2, 3, 4],
        [1, 2, 3, 4, 4],
        [2, 3, 4, 4, 4],
    ]
    mu_e = [_pertinencia_trap(erro, *s) for s in sets_e]
    mu_de = [_pertinencia_trap(de, *s) for s in sets_de]
    ativ_u = [0.0] * 5
    for i in range(5):
        for j in range(5):
            grau = min(mu_e[i], mu_de[j])
            out_idx = tabela[i][j]
            if grau > ativ_u[out_idx]:
                ativ_u[out_idx] = grau

    # Integracao numerica do centroide em [-350, 350]
    num = 0.0
    den = 0.0
    passo = 5.0
    u = -350.0
    while u <= 350.0:
        mu_agreg = 0.0
        for idx in range(5):
            if ativ_u[idx] > 0.0:
                val = min(ativ_u[idx], _pertinencia_trap(u, *sets_u[idx]))
                if val > mu_agreg:
                    mu_agreg = val
        num += u * mu_agreg
        den += mu_agreg
        u += passo

    if den == 0.0:
        return 0.0
    return max(-255.0, min(255.0, (num / den) * gu))


def resumir_grupo(nome: str, lista: list) -> None:
    print(f"\n==================== {nome} ({len(lista)} voltas) ====================")
    chaves = ["tempo_s", "ts_ms", "EVENTOS_999", "TEMPO_999_MS", "IAE", "MAE", "ISE", "RMSE", "ERRO_MAX", "TV_U"]
    for ch in chaves:
        vals = [item[ch] for item in lista]
        media = statistics.mean(vals)
        dp = statistics.stdev(vals) if len(vals) > 1 else 0.0
        print(f"  {ch:13s}: {media:10.3f}  (± {dp:.3f})")


def analisar_tudo(pasta_dados: str, pasta_graficos: str) -> None:
    arqs_pd = [a for a in sorted(glob.glob(os.path.join(pasta_dados, "PD_*.csv"))) if os.path.getsize(a) > 0]
    arqs_fz = [a for a in sorted(glob.glob(os.path.join(pasta_dados, "FUZZY_*.csv"))) if os.path.getsize(a) > 0]

    if not arqs_pd and not arqs_fz:
        print(f"Nenhum CSV válido encontrado em '{pasta_dados}/'.")
        return

    res_pd = [m for m in (calcular_metricas_arquivo(a) for a in arqs_pd) if m["amostras"] > 0]
    res_fz = [m for m in (calcular_metricas_arquivo(a) for a in arqs_fz) if m["amostras"] > 0]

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
        cor_pd = "#1f77b4"
        cor_fz = "#ff7f0e"

        # -----------------------------------------------------------------
        # GRAFICO 1: Series temporais (Erro e Sinal de Controle)
        # -----------------------------------------------------------------
        ex_pd = res_pd[0]
        ex_fz = res_fz[0]
        fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10.5, 6.2), sharex=False)
        ax1.plot(ex_pd["serie_t"], ex_pd["serie_e"], color=cor_pd, label="PD Clássico (Kp=5,5; Kd=3,0)", linewidth=1.25)
        ax1.plot(ex_fz["serie_t"], ex_fz["serie_e"], color=cor_fz, label="Fuzzy-PD Mamdani 5×5 (Gu=0,50)", linewidth=1.25, alpha=0.85)
        ax1.axhline(0, color="black", linestyle="--", linewidth=0.8)
        ax1.axhline(12, color="gray", linestyle=":", linewidth=0.7)
        ax1.axhline(-12, color="gray", linestyle=":", linewidth=0.7)
        ax1.set_ylabel("Erro de Posição (unid. sensor)")
        ax1.set_ylim(-27, 29)
        ax1.set_title("Resposta Temporal em Pista: Erro Lateral e Sinal de Controle (100 Hz)", pad=22)
        ax1.legend(loc="upper center", bbox_to_anchor=(0.5, 1.15), ncol=2, frameon=True)
        ax1.grid(True, alpha=0.28)

        ax2.plot(ex_pd["serie_t"], ex_pd["serie_u"], color=cor_pd, label="Sinal de Controle — PD", linewidth=1.15)
        ax2.plot(ex_fz["serie_t"], ex_fz["serie_u"], color=cor_fz, label="Sinal de Controle — Fuzzy-PD", linewidth=1.15, alpha=0.82)
        ax2.axhline(0, color="black", linestyle="--", linewidth=0.8)
        ax2.set_xlabel("Tempo (s)")
        ax2.set_ylabel("Correção u[k] (PWM)")
        ax2.set_ylim(-165, 185)
        ax2.legend(loc="upper center", bbox_to_anchor=(0.5, 1.14), ncol=2, frameon=True)
        ax2.grid(True, alpha=0.28)

        plt.tight_layout()
        f1 = os.path.join(pasta_graficos, "01_comparacao_temporal_pd_vs_fuzzy.png")
        plt.savefig(f1, dpi=300)
        plt.close(fig)

        # -----------------------------------------------------------------
        # GRAFICO 2: Barras com Media +- Desvio Padrao (5 voltas)
        # -----------------------------------------------------------------
        metricas_bar = [
            ("tempo_s", "Tempo de Volta (s)"),
            ("IAE", "IAE — Erro Absoluto Acumulado"),
            ("ISE", "ISE — Erro Quadrático Acumulado"),
            ("TV_U", "Esforço de Controle (TVu)"),
        ]
        fig, axes = plt.subplots(2, 2, figsize=(10, 6.8))
        for ax, (chave, titulo) in zip(axes.flat, metricas_bar):
            v_pd = [r[chave] for r in res_pd]
            v_fz = [r[chave] for r in res_fz]
            m_pd = statistics.mean(v_pd)
            m_fz = statistics.mean(v_fz)
            s_pd = statistics.stdev(v_pd) if len(v_pd) > 1 else 0.0
            s_fz = statistics.stdev(v_fz) if len(v_fz) > 1 else 0.0

            barras = ax.bar(
                ["PD Clássico", "Fuzzy-PD 5×5"],
                [m_pd, m_fz],
                yerr=[s_pd, s_fz],
                capsize=6,
                color=[cor_pd, cor_fz],
                alpha=0.88,
                width=0.52,
            )
            diff_pct = ((m_fz - m_pd) / m_pd * 100.0) if m_pd != 0 else 0.0
            sinal = "+" if diff_pct >= 0 else ""
            ax.set_title(f"{titulo}\n(Fuzzy vs. PD: {sinal}{diff_pct:.1f}%)", fontsize=10.5, fontweight="bold")
            ax.grid(True, axis="y", alpha=0.3)
            topo = max(m_pd + s_pd, m_fz + s_fz)
            ax.set_ylim(0, topo * 1.22)
            for b, m, s in zip(barras, [m_pd, m_fz], [s_pd, s_fz]):
                ax.text(
                    b.get_x() + b.get_width() / 2.0,
                    m + s + topo * 0.03,
                    f"{m:.2f} ± {s:.2f}" if topo < 100 else f"{m:.1f} ± {s:.1f}",
                    ha="center",
                    va="bottom",
                    fontsize=9,
                    fontweight="bold",
                )

        fig.suptitle(f"Comparação Quantitativa: PD vs. Fuzzy-PD Mamdani (n = {len(res_pd)} voltas)", fontsize=12, fontweight="bold")
        plt.tight_layout()
        f2 = os.path.join(pasta_graficos, "02_barras_metricas_pd_vs_fuzzy.png")
        plt.savefig(f2, dpi=300)
        plt.close(fig)

        # -----------------------------------------------------------------
        # GRAFICO 3: Distribuicao de Zonas de Erro na Pista (%)
        # -----------------------------------------------------------------
        zonas = ["Centralizado\n(|e| ≤ 6)", "Desvio Moderado\n(7 ≤ |e| ≤ 12)", "Borda / Curva\n(|e| > 12)", "Perda de Linha\n(erro = 999)"]
        ch_z = ["pct_centro", "pct_medio", "pct_borda", "pct_999"]
        pd_z = [statistics.mean([r[c] for r in res_pd]) for c in ch_z]
        fz_z = [statistics.mean([r[c] for r in res_fz]) for c in ch_z]

        x = list(range(len(zonas)))
        larg = 0.36
        fig, ax = plt.subplots(figsize=(9.5, 4.8))
        b1 = ax.bar([i - larg / 2 for i in x], pd_z, width=larg, label="PD Clássico", color=cor_pd, alpha=0.88)
        b2 = ax.bar([i + larg / 2 for i in x], fz_z, width=larg, label="Fuzzy-PD 5×5", color=cor_fz, alpha=0.88)
        for b in list(b1) + list(b2):
            h = b.get_height()
            ax.text(b.get_x() + b.get_width() / 2.0, h + 0.8, f"{h:.1f}%", ha="center", va="bottom", fontsize=9, fontweight="bold")
        ax.set_xticks(x)
        ax.set_xticklabels(zonas)
        ax.set_ylabel("Percentual do Tempo de Volta (%)")
        ax.set_ylim(0, max(pd_z + fz_z) * 1.18)
        ax.set_title("Distribuição do Tempo de Permanência por Faixa de Erro Lateral")
        ax.legend()
        ax.grid(True, axis="y", alpha=0.3)
        plt.tight_layout()
        f3 = os.path.join(pasta_graficos, "03_distribuicao_zonas_erro.png")
        plt.savefig(f3, dpi=300)
        plt.close(fig)

        # -----------------------------------------------------------------
        # GRAFICO 4: Mapa / Superficie de Controle (PD Linear vs. Fuzzy Nao Linear)
        # -----------------------------------------------------------------
        es_grid = [-24 + i * 2 for i in range(25)]
        des_grid = [-18 + j * 1.5 for j in range(25)]
        z_pd = [[max(-255.0, min(255.0, 5.5 * e + 3.0 * de)) for e in es_grid] for de in des_grid]
        z_fz = [[_avaliar_fuzzy_5x5(e, de, 0.50) for e in es_grid] for de in des_grid]

        from matplotlib.colors import LinearSegmentedColormap
        cmap_azul_laranja = LinearSegmentedColormap.from_list(
            "azul_branco_laranja",
            ["#0b3c6d", "#1f77b4", "#7ec4e6", "#ffffff", "#ffbe7d", "#ff7f0e", "#a84300"],
        )

        fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11.5, 4.8), sharey=True)
        im1 = ax1.imshow(z_pd, extent=[-24, 24, -18, 18], origin="lower", aspect="auto", cmap=cmap_azul_laranja, vmin=-180, vmax=180)
        ax1.set_title("PD Linear (Kp=5,5; Kd=3,0)", fontsize=10.5, fontweight="bold", pad=8)
        ax1.set_xlabel("Erro de Posição e[k]")
        ax1.set_ylabel("Variação do Erro Δe[k]")

        im2 = ax2.imshow(z_fz, extent=[-24, 24, -18, 18], origin="lower", aspect="auto", cmap=cmap_azul_laranja, vmin=-180, vmax=180)
        ax2.set_title("Fuzzy-PD 5×5 Não Linear (Gu=0,50)", fontsize=10.5, fontweight="bold", pad=8)
        ax2.set_xlabel("Erro de Posição e[k]")

        fig.subplots_adjust(wspace=0.14, top=0.84)
        cbar = fig.colorbar(im2, ax=[ax1, ax2], shrink=0.88, pad=0.03)
        cbar.set_label("Sinal de Controle u[k] (PWM)")
        fig.suptitle("Superfícies de Decisão: Plano Linear (PD) vs. Regras Mamdani (Fuzzy-PD)", fontsize=12, fontweight="bold", y=0.96)
        f4 = os.path.join(pasta_graficos, "04_superficie_controle_pd_vs_fuzzy.png")
        plt.savefig(f4, dpi=300, bbox_inches="tight")
        plt.close(fig)

        # -----------------------------------------------------------------
        # GRAFICO 5: Funcoes de Pertinencia Fuzzy-PD 5x5 (layout 2 + 1)
        # -----------------------------------------------------------------
        fig = plt.figure(figsize=(8.8, 6.4))
        gs = fig.add_gridspec(2, 4, hspace=0.52, wspace=0.46)
        ax_e = fig.add_subplot(gs[0, 0:2])
        ax_de = fig.add_subplot(gs[0, 2:4])
        ax_u = fig.add_subplot(gs[1, 1:3])

        cores_mf = ["#1f77b4", "#17becf", "#2ca02c", "#ff7f0e", "#d62728"]
        nomes_mf = ["MN", "N", "Z", "P", "MP"]
        paineis = [
            (
                ax_e,
                "(a) Erro Lateral e[k]",
                "Erro e[k] (unid. sensor)",
                (-24, 24),
                [-24, -12, 0, 12, 24],
                [(-24, -24, -18, -10), (-18, -10, -10, 0), (-8, 0, 0, 8), (0, 10, 10, 18), (10, 18, 24, 24)],
                [-21, -10, 0, 10, 21],
                [],
            ),
            (
                ax_de,
                "(b) Variação do Erro Δe[k]",
                "Derivada Δe[k] (unid. / 10 ms)",
                (-18, 18),
                [-18, -12, -6, 0, 6, 12, 18],
                [(-18, -18, -12, -6), (-12, -6, -6, 0), (-5, 0, 0, 5), (0, 6, 6, 12), (6, 12, 18, 18)],
                [-15, -6, 0, 6, 15],
                [],
            ),
            (
                ax_u,
                "(c) Saída de Controle u_bruta[k]",
                "Correção Bruta u[k] (antes de Gu = 0,50)",
                (-350, 350),
                [-350, -255, 0, 255, 350],
                [(-350, -350, -255, -160), (-200, -110, -110, -20), (-65, 0, 0, 65), (20, 110, 110, 200), (160, 255, 350, 350)],
                [-302, -110, 0, 110, 302],
                [-255, 255],
            ),
        ]
        for ax_p, titulo, xlabel, xlim, xticks, sets_p, lbls_x, vlines in paineis:
            for (a, b, c, d), cor, nome in zip(sets_p, cores_mf, nomes_mf):
                xs = [a, b, c, d]
                ys = [0.0, 1.0, 1.0, 0.0]
                ax_p.plot(xs, ys, color=cor, linewidth=2.3)
                ax_p.fill(xs, ys, color=cor, alpha=0.16)
                ax_p.text(lbls_x[nomes_mf.index(nome)], 1.04, nome, color=cor, ha="center", va="bottom", fontsize=11.5, fontweight="bold")
            for vl in vlines:
                ax_p.axvline(vl, color="gray", linestyle="--", linewidth=1.2)
            ax_p.set_title(titulo, fontsize=12.5, fontweight="bold", pad=8)
            ax_p.set_xlabel(xlabel, fontsize=11)
            ax_p.set_ylabel("Pertinência μ(x)", fontsize=11)
            ax_p.set_xlim(xlim)
            ax_p.set_ylim(0.0, 1.22)
            ax_p.set_xticks(xticks)
            ax_p.set_yticks([0.0, 0.5, 1.0])
            ax_p.tick_params(axis="both", labelsize=10.5)
            ax_p.grid(True, alpha=0.3)

        fig.suptitle("Funções de Pertinência do Controlador Fuzzy-PD Mamdani 5×5 (eFLL)", fontsize=14, fontweight="bold", y=0.98)
        f5 = os.path.join(pasta_graficos, "05_funcoes_pertinencia_fuzzy.png")
        plt.savefig(f5, dpi=300, bbox_inches="tight")
        plt.close(fig)

        print("\n[5 GRÁFICOS 300 DPI SALVOS NA PASTA graficos/]")
        for caminho_fig in (f1, f2, f3, f4, f5):
            print(f"  - {caminho_fig}")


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
    pasta_padrao = "dados_oficiais" if os.path.isdir("dados_oficiais") else "dados"
    p_ana.add_argument("--pasta", default=pasta_padrao)
    p_ana.add_argument("--graficos", default="graficos")

    args = parser.parse_args()
    if args.comando == "gravar":
        gravar_telemetria(args.porta, args.baud, args.controlador, args.volta, args.pasta)
    elif args.comando == "analisar":
        analisar_tudo(args.pasta, args.graficos)


if __name__ == "__main__":
    main()
