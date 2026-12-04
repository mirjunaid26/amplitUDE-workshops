#!/bin/bash
#SBATCH --job-name=pi_omp
#SBATCH --partition=ONBOARDING
#SBATCH --account=onboarding
#SBATCH --reservation=onboarding
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=1
#SBATCH --mem=2G
#SBATCH --time=00:10:00
#SBATCH --output=omp_%j.out
module load gcc
export OMP_NUM_THREADS=$SLURM_CPUS_PER_TASK
./pi_omp
