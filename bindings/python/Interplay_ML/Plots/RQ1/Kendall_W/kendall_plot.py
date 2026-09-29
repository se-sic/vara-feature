# Kendall's coefficient of concordance W across subject systems for prediction error and variance at each t sample size.

from pathlib import Path 
from matplotlib.ticker import MultipleLocator
import  matplotlib.pyplot as plot
import pandas as pd

INPUT_PATH = Path("bindings/python/Interplay_ML/Stats/Out/rq1_stats_res.csv")
PLOT_PATH = Path("bindings/python/Interplay_ML/Plots/RQ1")

SAMPLE_SIZES = ["T1", "T2", "T3"]

def getRQ1Res():
    df = pd.read_csv(INPUT_PATH)
    if "w_kendall" not in df.columns: 
        raise Exception(f"w_kendall not in {INPUT_PATH}")
    return df[["metric", "size", "w_kendall"]].copy()

def plot_kendall(df, Out):
    plot.rcParams.update({
        "font.family": "serif",
        "font.size": 14,
        "axes.labelsize": 14,
        "axes.titlesize": 14,
        "xtick.labelsize": 12,
        "ytick.labelsize": 13,
        "legend.fontsize": 13,
        "pdf.fonttype": 42,
    })
    fig, axes = plot.subplots(figsize=(10, 3.5))

    x = list(range(len(SAMPLE_SIZES)))

    for metric, marker, color, label, y_off in [("mre", "o", "#B23A48", r"$\overline{MRE}$", 10), ("var", "s", "#3A5A80", r"$Var$", -18)]:
        y = (df[df["metric"] == metric].set_index("size").reindex(SAMPLE_SIZES)["w_kendall"].to_numpy())
        axes.plot(x, y, marker=marker, color=color, label=label, linewidth=2, markersize=8, zorder=3)
        for x_i, y_i in zip(x, y):
            axes.annotate(f"{y_i:.2f}", (x_i, y_i), textcoords="offset points", xytext=(0,y_off), ha="center", fontsize=11, color=color, zorder=4)

    axes.set_xticks(x)
    axes.set_xticklabels([f"$t= {i+1}$" for i in x])
    axes.set_xlabel("Reference sample size")
    axes.set_ylabel("Kendall's $W$")
    axes.set_ylim(0, 0.6)
    axes.set_xlim(-0.3, len(SAMPLE_SIZES)-0.7)
    axes.legend(loc="upper center", bbox_to_anchor=(0.5, 1.12), ncol=2, frameon=False)
    axes.yaxis.set_major_locator(MultipleLocator(0.2))
    axes.yaxis.set_minor_locator(MultipleLocator(0.1))
    axes.grid(axis="y", which="both", linestyle=":", linewidth=0.4)
    axes.spines["top"].set_visible(False)
    axes.spines["right"].set_visible(False)

    fig.tight_layout()
    fig.savefig(Out, format="pdf", bbox_inches="tight")
    plot.close(fig)

def run():
    PLOT_PATH.mkdir(parents=True, exist_ok=True)
    df = getRQ1Res()
    out = PLOT_PATH / "kendall_w.pdf"
    plot_kendall(df, out)
    
if __name__ == "__main__":
    run()


