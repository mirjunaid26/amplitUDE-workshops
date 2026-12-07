<p class="kicker">Bonus · 10 minutes</p>

# Hello MPI + OpenMP

Real simulation codes often combine both kinds of parallelism: **MPI processes** spread over several nodes, and inside each process **OpenMP threads** that share that node's memory. This is called *hybrid* parallelism. Here is the smallest possible example: every process and every thread says hello.

## Step 1 · The program

```bash
mkdir -p ~/hybrid && cd ~/hybrid
cat > hello_hybrid.c << 'EOF'
#include <stdio.h>
#include <mpi.h>
#include <omp.h>
int main(int argc, char **argv) {
    int rank, size, len;
    char node[MPI_MAX_PROCESSOR_NAME];
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Get_processor_name(node, &len);
    printf("Hello MPI from rank %d of %d on %s\n", rank, size, node);
    #pragma omp parallel
    printf("  Hello OpenMP from thread %d of %d in rank %d\n",
           omp_get_thread_num(), omp_get_num_threads(), rank);
    MPI_Finalize();
    return 0;
}
EOF
```

Each MPI process prints one "Hello MPI" line with its rank and node name. Then `#pragma omp parallel` starts a team of threads inside that process, and every thread prints one "Hello OpenMP" line.

## Step 2 · The job script

A small version for today: **2 nodes, 4 processes, 2 threads each**, so 8 cores in total.

```bash
cat > hybrid.sh << 'EOF'
#!/bin/bash
#SBATCH --job-name=hello_hybrid
#SBATCH --partition=ONBOARDING
#SBATCH --account=onboarding
#SBATCH --reservation=onboarding
#SBATCH --nodes=2
#SBATCH --ntasks=4
#SBATCH --cpus-per-task=2
#SBATCH --mem-per-cpu=500M
#SBATCH --time=00:05:00
#SBATCH --output=hybrid_%j.out
module load gcc openmpi
export OMP_NUM_THREADS=$SLURM_CPUS_PER_TASK
srun --mpi=pmix ./hello_hybrid
EOF
```

| Option | Meaning here |
|---|---|
| `--nodes=2` | Spread the job over two machines |
| `--ntasks=4` | Start 4 MPI processes (ranks) |
| `--cpus-per-task=2` | Give every process 2 cores for its OpenMP threads |
| `OMP_NUM_THREADS` | Tells OpenMP to start exactly as many threads as cores were given |

## Step 3 · Compile and submit

```bash
module load gcc openmpi
mpicc -fopenmp -O2 hello_hybrid.c -o hello_hybrid
sbatch hybrid.sh
squeue -u $USER
```

When the job has left the queue:

```bash
cat hybrid_*.out
```

## What you should see

12 lines: 4 "Hello MPI" lines and 8 "Hello OpenMP" lines, for example:

```text
Hello MPI from rank 0 of 4 on ndstd001
  Hello OpenMP from thread 0 of 2 in rank 0
  Hello OpenMP from thread 1 of 2 in rank 0
Hello MPI from rank 2 of 4 on ndstd002
Hello MPI from rank 1 of 4 on ndstd001
  Hello OpenMP from thread 1 of 2 in rank 2
  Hello OpenMP from thread 0 of 2 in rank 1
  ...
```

Your node names and the order of the lines will be different, and they change from run to run.

!!! question "Look closely"
    - **Two node names:** the ranks are spread over two machines. That is MPI.
    - **"of 2" in every OpenMP line:** each rank got exactly 2 threads. That is OpenMP inside one node.
    - **Jumbled order:** nobody waits for anybody. Every process and thread prints the moment it is ready, because they all run at the same time.

## Scaling it up

The rule: **ntasks × cpus-per-task must fit into nodes × 112 cores.** Two full amplitUDE nodes have 224 cores, so the largest versions of this job are:

| Style | Options | Cores |
|---|---|---|
| Pure MPI | `--nodes=2 --ntasks=224 --cpus-per-task=1` | 224 × 1 |
| Hybrid | `--nodes=2 --ntasks=28 --cpus-per-task=8` | 28 × 8 |

The hybrid version prints 28 + 224 = 252 lines. Asking for `--ntasks=112 --cpus-per-task=8` on 2 nodes would need 896 cores, and Slurm rejects it.

!!! warning "Please do not submit the full-size versions today"
    They need both workshop nodes completely and would block everyone else. Try them later with your own account.

!!! abstract "Read more in the amplitUDE documentation"
    - [Parallelization (MPI, OpenMP, GPU)](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software_development/parallelization.html)
    - [Slurm queueing system](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/general/slurm.html)

[Bonus: Software, GPUs and data](06-software-data.md){ .md-button .md-button--primary }
