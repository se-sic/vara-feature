# Pairwise combination comparison of learning techniques by median prediction error and variance across the subject systems per sampling strategy. 
# Off-diagonal blocks correspond to a pair of learning techniques (row, column), encoding the row-minus-column difference per shared sampling 
# strategy on a blue-to-red scale. 
# Diagonal blocks show absolute values in greyscale. 
# Yellow-bordered blocks mark significant pairs in at least two thirds of the strategies.

from pathlib import Path
from ....Sampling.Config import PyStrat, Techniques
from matplotlib.colors import LinearSegmentedColormap, FuncNorm
from matplotlib.ticker import MaxNLocator
import matplotlib.pyplot as plot 
import matplotlib.cm as cm
import pandas as pd
import numpy as np
import math as math

INPUT_PATH = Path("bindings/python/Interplay_ML/Stats/Out")
PLOT_PATH = Path("bindings/python/Interplay_ML/Plots/RQ1")

SAMPLE_SIZES = ["T1", "T2", "T3"]
COLORMAP_GRID = LinearSegmentedColormap.from_list(
    "blue_red_div", ["#3A5A80", "#ffffff","#6D071A"], N=256
)

greys = cm.get_cmap("gray_r", 256)
COLORMAP_DIAG = LinearSegmentedColormap.from_list(
    "gray_reduced", greys(np.linspace(0.0, 0.75, 256)), N=256
)

BORDER_COLOR_SIG = "#FFB000"
METRICS = {"mre": r"$\overline{MRE}$", "var": "Var"}

def sqrt_fwd(x):
    return np.sign(x) * np.sqrt(np.abs(x))

def sqrt_inv(x):
    return np.sign(x) * (x ** 2)


def getRQ1Wides(metric, t):
    df = pd.read_csv(INPUT_PATH / f"rq1_wide_{metric}_{t}.csv", index_col=0)
    return df

def getRQ1Posthoc(metric, t):
    path = INPUT_PATH / f"rq1_posthoc_{metric}_{t}.csv"
    if not path.exists():
        return {}
    df = pd.read_csv(path)
    out = {}
    for _, row in df.iterrows():
        comb1, comb2, sig_bh = row["comb1"], row["comb2"], bool(row["sig_bh"])
        out[(comb1, comb2)] = sig_bh
        out[(comb2, comb1)] = sig_bh 
    return out

def create_diagonals(wide_csv, tech, strat):
    cols = [f"{s}_{tech}" for s in strat]
    return wide_csv[cols].median(axis=0).values.reshape(1, -1)

def create_offdiagonal(wide_csv, tech_row, tech_col, strat):
    cols_rows = [f"{s}_{tech_row}" for s in strat]
    cols_col = [f"{s}_{tech_col}" for s in strat]
    diff = wide_csv[cols_rows].values - wide_csv[cols_col].values
    return np.median(diff, axis=0).reshape(1, -1)

def count_sig_bh(tech_row, tech_col, strat, posthoc):
    return sum(1 for s in strat if posthoc.get((f"{s}_{tech_row}", f"{s}_{tech_col}"), False))

def plot_kaltenecker(metric, t, strat, out):
    plot.rcParams.update({
        "font.family": "serif",
        "font.size": 14,
        "axes.labelsize": 14,
        "axes.titlesize": 14,
        "xtick.labelsize": 12,
        "ytick.labelsize": 13,
        "legend.fontsize": 16,
        "pdf.fonttype": 42,
    })

    wide_df = getRQ1Wides(metric, t)
    posthoc_df = getRQ1Posthoc(metric, t)

    diag_df = np.concatenate([create_diagonals(wide_df, tech, strat).flatten() for tech in Techniques])
    diag_vmin, diag_vmax = float(diag_df.min()), float(diag_df.max())
    offdiag_df = np.concatenate([create_offdiagonal(wide_df, t_r, t_c, strat).flatten() for t_r in Techniques for t_c in Techniques if t_r != t_c])
    offdiag_max = float(np.abs(offdiag_df).max()) #np.quantile with q=0.75
    offdiag_norm = FuncNorm((sqrt_fwd, sqrt_inv), vmin=-offdiag_max, vmax=offdiag_max)
    offdiag__vmin, offdiag_vmax = -offdiag_max, offdiag_max

    threshold = math.ceil(2*len(strat)/3)

    fig, axes = plot.subplots(len(Techniques), len(Techniques), figsize=(14,10))
    fig.subplots_adjust(wspace=0.1, hspace=0.1, left=0.10, right=0.85, top=0.85, bottom=0.15)

    diag_im = off_im = None

    for i, tech_row in enumerate(Techniques):
        for j, tech_col in enumerate(Techniques):
            ax = axes[i, j]

            if i==j:
                mx = create_diagonals(wide_df, tech_row, strat)
                diag_im = ax.imshow(mx, cmap=COLORMAP_DIAG, vmin=diag_vmin, vmax=diag_vmax, aspect="auto")
            else:
                mx = create_offdiagonal(wide_df, tech_row, tech_col, strat)
                off_im = ax.imshow(mx, cmap=COLORMAP_GRID, norm=offdiag_norm, aspect="auto") #vmin=offdiag__vmin, vmax=offdiag_vmax, aspect="auto")
                if count_sig_bh(tech_row, tech_col, strat, posthoc_df) >= threshold:
                    for spine in ax.spines.values():
                        spine.set_linewidth(4)
                        spine.set_edgecolor(BORDER_COLOR_SIG)

            if i==len(Techniques) - 1:
                ax.set_xticks(range(len(strat)))
                ax.set_xticklabels(strat,rotation=45, ha="right", fontsize=15)
                ax.xaxis.set_ticks_position("bottom")
                ax.xaxis.set_label_position("bottom")
            #if j==0:
                #ax.set_yticks(range(len(strat)))
                #ax.set_yticklabels(strat, fontsize=10)
                #ax.yaxis.set_ticks_position("left")
            else:
                ax.set_xticks([])
                #ax.set_yticks([])
            
            ax.set_yticks([])
            #ax.set_xticks([])
            
    for i, tech in enumerate(Techniques):
        axes[i, 0].set_ylabel(tech, fontsize=13, rotation=0, ha="right", va="center", labelpad=15)
        axes[0, i].set_title(tech, fontsize=13, pad=8)

    diag_cax = fig.add_axes((0.9, 0.5, 0.015, 0.3))  
    diag_colbar = fig.colorbar(diag_im, cax=diag_cax) # type: ignore
    diag_colbar.set_label(f"{METRICS[metric]} (diagonal)", fontsize=14)
    diag_colbar.ax.yaxis.set_major_locator(MaxNLocator(nbins=5))

    offdiag_cax = fig.add_axes((0.9, 0.15, 0.015, 0.3))
    offdiag_colbar = fig.colorbar(off_im, cax=offdiag_cax) # type: ignore
    offdiag_colbar.set_label("row $-$ column difference (off-diagonal)", fontsize=14)

    exp = np.floor(np.log10(offdiag_max))
    nice = np.floor(offdiag_max / (10 ** exp)) * (10 ** exp)
    ticks = [-nice, -nice/4, 0, nice/4, nice]
    offdiag_colbar.set_ticks(ticks)
    offdiag_colbar.set_ticklabels([f"{t:g}".replace("-", "-") for t in ticks])

    fig.savefig(out, format="pdf", bbox_inches="tight")
    plot.close(fig)

def run():
    PLOT_PATH.mkdir(parents=True, exist_ok=True)
    for t in SAMPLE_SIZES:
        plot_kaltenecker("mre", t, list(PyStrat.keys()), PLOT_PATH / f"kaltenecker_mre_{t}.pdf")
        plot_kaltenecker("var", t, [s for s in PyStrat if s not in {"twise", "sbs"}], PLOT_PATH / f"kaltenecker_var_{t}.pdf")

if __name__ == "__main__":
    run()
