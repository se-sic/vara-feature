This is a description for the general setup of the conceptual replication of Marcel Niedballa for the thesis: Revisiting Sampling-Strategy-
Machine-Learning Interplay: A Conceptual Replication. 


First we need following tools to even run the project: 
    - CMake, Ninja and an installed version of Rust
    - Python 3.13
    - Additional python libraries: numpy, scipy, scikit-learn and pandas
    - Access the to the cluster of the SE chair to run the samples

To set up VaRA and all related requirements of this repo, refer to /vara-feature/README.md.
Regarding unit tests, one can, after having fullfilled all upper requirements, run: ninja -C build VaRABDDSampleUnitTests 
                                                                                    ./build/unittests/BDDSample/VaRABDDSampleTest

Workflow:

1. At first the generation of t-wise samples. This is done via: 'sbatch tsizes_file.sh'
    --> Result: The necessary samples for all t-sizes for each subject system, which can be found in bindings/python/Interplay_ML/Samples/T{1,2,3}
    --> If the slurm job takes too long, one can alternatively use 'sbatch fallback_tsizes.sbatch', which generates the samples of t=3 for the larger systems, but the generated sies are only printed in the terminal, they'd have to be copy pasted into Samples/twise_sizes.csv

2. The next step is to count all valid configurations per subject system and merge the sizes of each t-wise sample generated in step 1. This is done by invoking Controller.py with the arg 'mergetsizes' argument, which returns a file for all t-wise sizes, followed by invoking Controller.py again with the argument 'validconfigs', which returns the number of all valid configurations of the systems.
    --> Result: CSV with all t-wise sizes per subject system and with the number of valid configurations, found in bindings/python/Interplay_ML/Samples/

3. Next I would recommend generating the samples for both research questions, which might take a while. To do so, one has to do the following: 'sbatch sampling.sh' and then 'sbatch sampling_rq2.sh'. 
    --> Result: All the sample files for both resaerch question, which can then be found in bindings/python/Interplay_ML/Samples/RQ1 and bindings/python/Interplay_ML/Samples/RQ2 respectively

4. After the samping procedure, we have switch to the machine-learning part. This means, we first have to tune on a sample set, that is not part of the evaluation set. For this, we first generate such a sample by using following command: 'sbatch tuning_sample.sh'
    --> Result: Generates for all samples the seed-0 samples in bindings/python/Interplay_ML/Samples

5. With this, we can start with the tuning process. This is done via 'sbatch main_tuning.sh', followed by 'sbatch merge_tunes.sh' to get a grid of hyperparameter values for all combinations.
    --> Result: File with tuned grids is in bindings/python/Interplay_ML/ML/Grids/grid_search_params.json

6. Next comes the fitting process, our main goal: For this, we envoke 'sbatch main_fitting.sh', followed by 'sbatch merge_fittings.sh'. This creates all results for both RQ1 and RQ2 respectively.
    --> Result: CSV's in  bindings/python/Interplay_ML/Results

7. To verify whether our results are statistically significant, we have to run tests. Before this happens, we first change the CSV's in our results to suit the expected of our tests. For this we run our aggregation files in bindings/python/Interplay_ML/Stats/Aggregate_RQ1 and bindings/python/Interplay_ML/Stats/Aggregate_RQ2
    --> Result: Aggregated CSV's in  bindings/python/Interplay_ML/Stats/Out/rq{1,2}_mre.csv and  bindings/python/Interplay_ML/Stats/Out/rq{1,2}_var.csv and the same versions in the wide format  bindings/python/Interplay_ML/Stats/Outrq1_wide_{mre,var}_T{1,2,3}.csv

8. Next we run our tests. For each resaerch question we have to invoke different tests, whose explanations can be taken from the written work. For this we invoke teh files in bindings/python/Interplay_ML/Stats/Tests_RQ1 and bindings/python/Interplay_ML/Stats/Tests_RQ2
    --> Result: Results of statistical tests for both research questions can be found in bindings/python/Interplay_ML/Stats/Out

9. At last, if we aim to perform the visualisation of the results, we have to invoke all plot scripts, which can be found in bindings/python/Interplay_ML/Plots/RQ1 and bindings/python/Interplay_ML/Plots/RQ2
    --> Result: The PDF's for the generated plots