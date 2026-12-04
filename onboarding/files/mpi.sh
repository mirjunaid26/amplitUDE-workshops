#!/bin/bash
#SBATCH --job-name=pi_mpi
#SBATCH --partition=ONBOARDING
#SBATCH --account=onboarding
#SBATCH --reservation=onboarding
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=1
#SBATCH --mem-per-cpu=500M
#SBATCH --time=00:10:00
#SBATCH --output=mpi_%j.out
module load gcc openmpi
srun --mpi=pmix ./pi_mpi
