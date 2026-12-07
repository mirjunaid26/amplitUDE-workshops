<p class="kicker">Bonus · 10 minutes</p>

# CPU vs. GPU: the same matrix maths

In the workshop we showed this as a live demo. Here you can run it yourself: multiply two matrices of 8192 × 8192 numbers, about a trillion operations, first on 8 CPU cores and then on one GPU.

## Step 0 · Check that PyTorch is available

The demo needs Python with PyTorch on a GPU node. Check it with a short interactive test first:

```bash
srun -p ONBOARDING -A onboarding --reservation=onboarding --gres=gpu:1 -t 5 \
  bash -c 'module load anaconda3/2023; python3 -c "import torch; print(torch.__version__, torch.cuda.is_available())"'
```

You should see a version number and `True`. If you get `ModuleNotFoundError: No module named 'torch'`, the module has no PyTorch: ask us, or see [Python environments on amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software/python_amplitude.html).

## Step 1 · The Python script

```bash
mkdir -p ~/gpu-demo && cd ~/gpu-demo
cat > matmul.py << 'EOF'
# matmul.py: the same matrix multiplication on CPU and GPU
import torch, time
n = 8192
a, b = torch.rand(n, n), torch.rand(n, n)

t = time.time(); a @ b
print(f"CPU: {time.time() - t:.2f} s")

a, b = a.cuda(), b.cuda(); a @ b    # copy to the GPU + warm-up
torch.cuda.synchronize(); t = time.time(); a @ b
torch.cuda.synchronize()
print(f"GPU: {time.time() - t:.4f} s")
EOF
```

Two details matter for a fair timing:

- **Warm-up:** the first GPU call includes start-up costs, so we do one multiplication before timing.
- **`synchronize()`:** the GPU works in the background; this waits until it has really finished, otherwise the clock stops too early.

The copy to the GPU is left out of the timing on purpose. That is fair only when your data stays on the GPU, as it does in real deep-learning training.

## Step 2 · The job script

```bash
cat > matmul.sh << 'EOF'
#!/bin/bash
#SBATCH --job-name=matmul
#SBATCH --partition=ONBOARDING
#SBATCH --account=onboarding
#SBATCH --reservation=onboarding
#SBATCH --gres=gpu:1
#SBATCH --cpus-per-task=8
#SBATCH --mem=16G
#SBATCH --time=00:10:00
#SBATCH --output=matmul_%j.out

module load anaconda3/2023
export OMP_NUM_THREADS=$SLURM_CPUS_PER_TASK
nvidia-smi -L
python3 matmul.py
EOF
```

| Line | Why |
|---|---|
| `--gres=gpu:1` | One GPU. In the workshop partition that is a MIG slice: one seventh of an H100 with 10 GB. Without this line, no GPU |
| `--cpus-per-task=8` | Eight CPU cores for the CPU part |
| `OMP_NUM_THREADS` | Makes PyTorch use exactly those 8 cores, so the comparison is fair |
| `nvidia-smi -L` | Prints which GPU the job got |

## Step 3 · Submit and read

```bash
sbatch matmul.sh
squeue -u $USER
```

When the job has left the queue:

```bash
cat matmul_*.out
```

You get the GPU name and two lines, `CPU: … s` and `GPU: … s`. Guess before you look: how much faster is one seventh of a GPU than eight CPU cores?

!!! question "Think about it"
    - Divide the CPU time by the GPU time: that is the speedup.
    - A full H100 is about seven times bigger than the slice you used. With your own account, try `--partition=GPU-big` and drop the account and reservation lines.
    - Try `n = 2048` instead of 8192. Does the GPU still win by as much? Small problems leave most of the GPU idle.

!!! abstract "Read more in the amplitUDE documentation"
    - [AI workloads on amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software/ai_workloads_amplitude.html)
    - [Python environments on amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software/python_amplitude.html)

[Bonus: Software, GPUs and data](06-software-data.md){ .md-button .md-button--primary }
