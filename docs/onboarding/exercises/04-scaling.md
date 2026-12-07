<p class="kicker">Hands-on 4 · 20 minutes</p>

# Threads vs. processes: race them

Both programs compute π as the area under 4/(1+x²) between 0 and 1, by adding up 10 billion thin slices.

- The **OpenMP** version uses **threads** that share one node's memory. You request them with `--cpus-per-task`.
- The **MPI** version uses **processes** that each have their own memory and can run on several nodes. You request them with `--ntasks`.

## Step 1 · The OpenMP program

```bash
mkdir -p ~/scaling && cd ~/scaling
cat > pi_omp.c << 'EOF'
// pi_omp.c: pi = area under 4/(1+x*x) from 0 to 1
#include <stdio.h>
#include <omp.h>
int main(void) {
    long long N = 10000000000LL;
    double h = 1.0 / N, sum = 0.0, t0 = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum)
    for (long long i = 0; i < N; i++) {
        double x = (i + 0.5) * h;
        sum += 4.0 / (1.0 + x * x);
    }
    printf("threads=%d pi=%.10f time=%.2fs\n",
           omp_get_max_threads(), sum * h, omp_get_wtime() - t0);
    return 0;
}
EOF
```

One line makes it parallel: `#pragma omp parallel for` splits the loop across threads, and
`reduction(+:sum)` adds up their partial sums.

## Step 2 · The MPI program

```bash
cat > pi_mpi.c << 'EOF'
// pi_mpi.c: same sum, split across processes
#include <stdio.h>
#include <mpi.h>
int main(int argc, char **argv) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    long long N = 10000000000LL;
    double h = 1.0 / N, local = 0.0, pi, t0 = MPI_Wtime();
    for (long long i = rank; i < N; i += size) {
        double x = (i + 0.5) * h;  local += 4.0 / (1.0 + x * x);
    }
    MPI_Reduce(&local, &pi, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) printf("ranks=%d pi=%.10f time=%.2fs\n",
                          size, pi * h, MPI_Wtime() - t0);
    MPI_Finalize();  return 0;
}
EOF
```

Each process (rank) sums its own slices in its own memory. `MPI_Reduce` collects the partial sums in one message.

In the job script, `srun --mpi=pmix` starts one copy of the program per task and connects them through Slurm's PMIx interface. With the Open MPI module on amplitUDE, plain `srun` without `--mpi=pmix` does not work.

## Step 3 · The two job scripts

```bash
cat > omp.sh << 'EOF'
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
EOF

cat > mpi.sh << 'EOF'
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
EOF
```

## Step 4 · Compile both programs on the login node

```bash
module load gcc openmpi
gcc -O2 -fopenmp pi_omp.c -o pi_omp
mpicc -O2 pi_mpi.c -o pi_mpi
ls -l pi_omp pi_mpi
```

## Step 5 · Submit 1, 2, 4 and 8 cores of each

Options on the command line override the script. While you wait: guess the speedup at 8 cores!

```bash
for c in 1 2 4 8; do
  sbatch --cpus-per-task=$c omp.sh
  sbatch --ntasks=$c mpi.sh
done
squeue -u $USER
```

## Step 6 · Collect your times

When the queue is empty:

```bash
grep -h time= omp_*.out mpi_*.out
```

Speedup = time on 1 core ÷ time on *n* cores.

| Cores | OpenMP time | OpenMP speedup | MPI time | MPI speedup |
|---|---|---|---|---|
| 1 | | 1× | | 1× |
| 2 | | | | |
| 4 | | | | |
| 8 | | | | |
{ .results }

!!! question "Think about it"
    - Do both versions scale the same way?
    - The instructor runs the MPI version on **two whole nodes**. Could the OpenMP version do that? Why not?
    - How many cores would you request for this job?

??? info "Download the files instead"
    If copying does not work for you, download the files and upload them to amplitUDE:
    [pi_omp.c](../files/pi_omp.c) · [pi_mpi.c](../files/pi_mpi.c) · [omp.sh](../files/omp.sh) · [mpi.sh](../files/mpi.sh)

!!! abstract "Read more in the amplitUDE documentation"
    - [Parallelization (MPI, OpenMP, GPU)](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software_development/parallelization.html)
    - [Slurm queueing system, including an MPI job example](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/general/slurm.html)
    - [Available software modules on amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/amplitUDE/available_modules.html)

[Bonus: Hello MPI + OpenMP](05-hybrid.md){ .md-button .md-button--primary }
