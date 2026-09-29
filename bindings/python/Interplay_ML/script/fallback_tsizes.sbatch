#!/bin/bash
#SBATCH --job-name=tsizes_fallback
#SBATCH --output=/scratch/mani00001/slurm_logs/tsizes_%A_%a.out
#SBATCH --constraint=kine
#SBATCH --time=48:00:00
#SBATCH --mem=8G
#SBATCH --partition=anywhere
#SBATCH --mail-user=mani00001@stud.uni-saarland.de
#SBATCH --mail-type=END,FAIL
#SBATCH --array=0-3

SYSTEMS=(7z Hippacc JavaGC VP9)

IDX=$SLURM_ARRAY_TASK_ID
SYS=${SYSTEMS[$IDX]}
srun bash "$SLURM_SUBMIT_DIR/run_tsizes.sh" "$SYS" 3