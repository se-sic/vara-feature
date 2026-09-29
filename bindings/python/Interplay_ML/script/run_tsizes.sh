#!/bin/bash

set -e
REPO=$(cd "$SLURM_SUBMIT_DIR/../../../.." && pwd)
cd "$REPO"
source .venv/bin/activate
export PYTHONPATH="$REPO/build/bindings/python/vara-feature:$PYTHONPATH"

SYS=$1
T=$2
SIZE=$(./build/bin/random_sampler "Random_Sampler/examples/${SYS}.xml" tsizes "$T" | tail -1)
echo "${SYS},${T},${SIZE}"