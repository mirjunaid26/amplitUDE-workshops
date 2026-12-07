<p class="kicker">Bonus · take-home · 30 minutes</p>

# Conda and a full H100 node

Train a small neural network on **1, 2 and 4 H100 GPUs** of one node, with PyTorch installed in your own conda environment. This is how most AI work on amplitUDE looks: an environment you control, and a framework that spreads the work over several GPUs.

!!! warning "With your own amplitUDE account, after the workshop"
    Part C needs a full GPU node in the `GPU-big` partition, which is not part of today's workshop reservation. Parts A and B also work today in the `ONBOARDING` partition, on a small slice of a GPU.

## Part A · Your own environment, in a workspace

A PyTorch environment takes 5 to 8 GB. Your HOME has only 50 GB, so put the environment into a workspace:

```bash
ws_allocate gpu-env 30
module load anaconda3/2023
eval "$(conda shell.bash hook)"
conda create -y -p $(ws_find gpu-env)/torch -c conda-forge --override-channels python=3.11
conda activate $(ws_find gpu-env)/torch
pip install --no-cache-dir torch
python -c "import torch; print(torch.__version__)"
```

This takes 5 to 10 minutes, mostly downloading. `-p` puts the environment at a path you choose instead of in your HOME, and `--no-cache-dir` stops pip from filling your HOME with download caches.

??? info "Why conda-forge?"
    `-c conda-forge --override-channels` installs from the free community channel only. The default Anaconda channels have licence terms for larger organisations, so we avoid them.

## Part B · Check the GPU

Create the benchmark script first. It trains a small convolutional network on random images, so there is nothing to download:

```bash
mkdir -p ~/gpu-bonus && cd ~/gpu-bonus
cat > ddp_bench.py << 'EOF'
# ddp_bench.py: train a small CNN on random images with 1 to N GPUs (PyTorch DDP)
import os, time, torch, torch.nn as nn, torch.distributed as dist
from torch.nn.parallel import DistributedDataParallel as DDP

def main():
    gpu = torch.cuda.is_available()
    dist.init_process_group("nccl" if gpu else "gloo")
    rank, world = dist.get_rank(), dist.get_world_size()
    local = int(os.environ["LOCAL_RANK"])
    dev = torch.device(f"cuda:{local}" if gpu else "cpu")
    if gpu:
        torch.cuda.set_device(dev)

    model = nn.Sequential(
        nn.Conv2d(3, 64, 3, 2, 1), nn.ReLU(),
        nn.Conv2d(64, 128, 3, 2, 1), nn.ReLU(),
        nn.Conv2d(128, 256, 3, 2, 1), nn.ReLU(),
        nn.Conv2d(256, 512, 3, 2, 1), nn.ReLU(),
        nn.Conv2d(512, 512, 3, 1, 1), nn.ReLU(),
        nn.AdaptiveAvgPool2d(1), nn.Flatten(), nn.Linear(512, 1000),
    ).to(dev, memory_format=torch.channels_last)
    model = DDP(model, device_ids=[local] if gpu else None)
    opt = torch.optim.SGD(model.parameters(), lr=0.01, momentum=0.9)
    loss_fn = nn.CrossEntropyLoss()

    batch = int(os.environ.get("BATCH", 256))     # images per GPU per step
    steps = int(os.environ.get("STEPS", 60))
    warmup = min(10, steps // 2)
    x = torch.randn(batch, 3, 224, 224, device=dev).to(memory_format=torch.channels_last)
    y = torch.randint(0, 1000, (batch,), device=dev)

    def sync():
        if gpu:
            torch.cuda.synchronize()
        dist.barrier()

    for step in range(steps):
        if step == warmup:
            sync(); t0 = time.time()
        with torch.autocast(dev.type, dtype=torch.bfloat16):
            loss = loss_fn(model(x), y)
        opt.zero_grad(set_to_none=True)
        loss.backward()                     # DDP averages the gradients of all GPUs here
        opt.step()
    sync()
    rate = (steps - warmup) * batch * world / (time.time() - t0)
    if rank == 0:
        name = torch.cuda.get_device_name(dev) if gpu else "CPU"
        print(f"gpus={world} images/s={rate:.0f} per_gpu={rate/world:.0f} ({name})")
    dist.destroy_process_group()

if __name__ == "__main__":
    main()
EOF
```

Then a short test job on one GPU. Today, in the workshop partition, you get a MIG slice: one seventh of an H100.

```bash
cat > gpu_check.sh << 'EOF'
#!/bin/bash
#SBATCH --job-name=gpu_check
#SBATCH --partition=ONBOARDING
#SBATCH --account=onboarding
#SBATCH --reservation=onboarding
#SBATCH --gres=gpu:1
#SBATCH --cpus-per-task=8
#SBATCH --mem=16G
#SBATCH --time=00:10:00
#SBATCH --output=gpu_check_%j.out
module load anaconda3/2023
eval "$(conda shell.bash hook)"
conda activate $(ws_find gpu-env)/torch
nvidia-smi -L
BATCH=32 torchrun --standalone --nproc_per_node=1 ddp_bench.py
EOF
sbatch gpu_check.sh
```

`gpu_check_<jobid>.out` should list one GPU and end with a line such as `gpus=1 images/s=… (NVIDIA H100 PCIe MIG 1g.10gb)`. With your own account later, drop the account and reservation lines and use `--partition=GPU-small`.

## Part C · One full node, four H100 GPUs

`torchrun` starts one process per GPU. PyTorch **DistributedDataParallel (DDP)** gives every GPU its own batch of images, and after each step the GPUs average their gradients, so all four copies of the model stay identical. More GPUs, more images per second.

```bash
cat > ddp_full_node.sh << 'EOF'
#!/bin/bash
#SBATCH --job-name=ddp_bench
#SBATCH --partition=GPU-big
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --gres=gpu:4
#SBATCH --cpus-per-task=32
#SBATCH --mem=128G
#SBATCH --time=00:20:00
#SBATCH --output=ddp_%j.out
module load anaconda3/2023
eval "$(conda shell.bash hook)"
conda activate $(ws_find gpu-env)/torch
nvidia-smi --query-gpu=index,name,memory.total --format=csv
for n in 1 2 4; do
  torchrun --standalone --nproc_per_node=$n ddp_bench.py
done
EOF
sbatch ddp_full_node.sh
```

| Option | Meaning |
|---|---|
| `--gres=gpu:4` | All four H100 GPUs of one node |
| `--cpus-per-task=32` | 8 CPU cores per GPU, to feed it with data |
| `--ntasks=1` | Slurm starts one task; `torchrun` then starts one process per GPU itself |
| `--nproc_per_node=$n` | How many GPUs this run uses: 1, then 2, then 4 |

When the job is done:

```bash
grep gpus= ddp_*.out
```

You get three lines, `gpus=1`, `gpus=2` and `gpus=4`, each with images per second for the whole node and per GPU.

!!! question "Think about it"
    - Compare the `images/s` of 4 GPUs with 1 GPU. How close to 4× do you get?
    - Look at `per_gpu`: does each GPU get slower when more GPUs work together? Every step, the GPUs exchange their gradients over the PCIe bus, and that costs time.
    - Try `BATCH=64` and `BATCH=512` in front of `torchrun`. Bigger batches mean more computing per exchange. What happens to the scaling?

!!! abstract "Read more in the amplitUDE documentation"
    - [Python environments on amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software/python_amplitude.html)
    - [AI workloads on amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software/ai_workloads_amplitude.html)

[Next: Quick reference](../reference.md){ .md-button .md-button--primary }
