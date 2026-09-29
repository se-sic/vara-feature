# Number of subject systems whose prediction error or variance decreases significantly at each proportion transition, per learning technique. 
# Prediction Error: Annotations in each cell show the number of significant systems out of the analysed ones and the median prediction error 
#                   decrease (Delta)) for that transition.
# Variability: Annotations in each cell show the number of significant systems out of the analysed ones and the median ratio across subject systems between 
#              the variance at the larger and at the smaller proportion.

from pathlib import Path
from ....Sampling.Config import PyStrat, Techniques, Systems
from matplotlib.colors import LinearSegmentedColormap
import matplotlib.pyplot as plot 
import pandas as pd

INPUT_PATH = Path("bindings/python/Interplay_ML/Stats/Out")
PLOT_PATH = Path("bindings/python/Interplay_ML/Plots/RQ2")

COLORMAP_GRID = LinearSegmentedColormap.from_list(
    "blue_red_div", ["#ffffff", "#6D071A"], N=256
)

STEPS = [
    ("0.01", "0.02"),
    ("0.02", "0.05"),
    ("0.05", "0.10"),
    ("0.10", "0.15"),
    ("0.15", "0.20")
]

STEP_LABELS = [f"{step1} -> {step2}" for step1, step2 in STEPS]

CSV_LABELS = ["Prop0.01->Prop0.02", "Prop0.02->Prop0.05", "Prop0.05->Prop0.1", "Prop0.1->Prop0.15", "Prop0.15->Prop0.2"]
METRICS = {"mre": {"file": "rq2_summary_per_tech.csv", "annot_col": "median_diff", "cbar": "Share of systems with \nsignificant $\overline{MRE}$ reduction"},
                                      "var": {"file": "rq2_var_summary_per_tech.csv", "annot_col": "median_log10_ratio", "cbar": "Share of systems with \nsignificant $Var$ reduction"}
                                     }

def getRQ2Res(metric):
    df = pd.read_csv(INPUT_PATH / METRICS[metric]["file"])
    return df

def plot_steps(metric, out):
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

    df = getRQ2Res(metric)
    config = METRICS[metric]
    mx = df.pivot(index="technique", columns="label", values="num_sig_bh").reindex(index=Techniques, columns=CSV_LABELS)
    n_mx = df.pivot(index="technique", columns="label", values="num_systems").reindex(index=Techniques, columns=CSV_LABELS)
    annot_mx = df.pivot(index="technique", columns="label", values=config["annot_col"]).reindex(index=Techniques, columns=CSV_LABELS)
    share_mx = mx / n_mx

    fig, axes = plot.subplots(figsize=(10, 5))
    im = axes.imshow(share_mx.values, cmap=COLORMAP_GRID, vmin=0, vmax=1, aspect="auto")

    axes.set_xticks(range(len(STEP_LABELS)))
    axes.set_xticklabels(STEP_LABELS, rotation=45, ha="right")
    axes.set_yticks(range(len(Techniques)))
    axes.set_yticklabels(Techniques)
    axes.set_xlabel("Proportion transition")
    axes.set_ylabel("ML technique")

    for i in range(len(Techniques)):
        for j in range(len(STEP_LABELS)):
            sig = int(mx.values[i, j])
            n = int(n_mx.values[i, j])
            annot = float(annot_mx.values[i, j]) #type: ignore

            if metric == "mre":
                annot_text = f"Δ={annot:.3f}"
            else:
                annot_text = f"x{10 ** annot:.2f}"
            
            text_color = "white"
            axes.text(j, i, f"{sig}/{n}\n{annot_text}", ha="center", va="center", fontsize=10, color=text_color, weight="bold", linespacing=1)
    
    col_bar = fig.colorbar(im, ax=axes, shrink=1, pad=0.05)
    col_bar.set_label(config["cbar"], fontsize=12)
    col_bar.set_ticks([0, 0.2, 0.4, 0.6, 0.8, 1.0])

    fig.tight_layout()
    fig.savefig(out, format="pdf", bbox_inches="tight")
    plot.close(fig)


def run():
    PLOT_PATH.mkdir(parents=True, exist_ok=True)
    plot_steps("mre", PLOT_PATH / "step_mre.pdf")
    plot_steps("var", PLOT_PATH / "step_var.pdf")

if __name__ == "__main__":
    run()
