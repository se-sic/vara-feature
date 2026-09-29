#!/bin/bash
#SBATCH --job-name=tsizes_file
#SBATCH --output=/scratch/mani00001/slurm_logs/tsizes_file_%A_%a.out
#SBATCH --constraint=kine
#SBATCH --time=24:00:00
#SBATCH --mem=64G
#SBATCH --partition=anywhere
#SBATCH --mail-user=mani00001@stud.uni-saarland.de
#SBATCH --mail-type=END,FAIL
#SBATCH --array=0-29

set -e
REPO=$(cd "$SLURM_SUBMIT_DIR/../../../.." && pwd)
cd "$REPO"
source .venv/bin/activate
export PYTHONPATH="$REPO/build/bindings/python/vara-feature:$PYTHONPATH"

SYSTEMS=(7z BerkeleyDBC Dune Hippacc Irzip JavaGC LLVM Polly VP9 x264)
TS=(1 2 3)
IDX=$SLURM_ARRAY_TASK_ID
SYS=${SYSTEMS[$((IDX/3))]}
T=${TS[$((IDX%3))]}

python -m bindings.python.Interplay_ML.Sampling.Controller writetsizes "$SYS" "$T"