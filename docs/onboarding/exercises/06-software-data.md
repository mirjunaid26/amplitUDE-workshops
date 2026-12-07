<p class="kicker">Bonus · 20 minutes</p>

# Software, GPUs and data

Three things you will need as soon as you run your own work: software from modules inside a job, a GPU job, and a sensible place for your data.

## 1 · Modules inside a job script

Installed software is not active by default. A job does not inherit what you loaded in your terminal, so **load modules inside the job script**, after the `#SBATCH` lines.

First see what the login node uses:

```bash
python3 --version
module avail 2>&1 | grep -i anaconda
```

Then create and submit a job that loads Anaconda's Python:

```bash
mkdir -p ~/bonus-software && cd ~/bonus-software
cat > run_module.sh << 'EOF'
#!/bin/bash
#SBATCH --job-name=module-test
#SBATCH --partition=ONBOARDING
#SBATCH --account=onboarding
#SBATCH --reservation=onboarding
#SBATCH --time=00:05:00
#SBATCH --mem=1G
#SBATCH --output=module_%j.out
module load anaconda3/2023
python3 --version
which python3
EOF
sbatch run_module.sh
```

When the job is done:

```bash
cat module_*.out
```

The job reports a newer Python than the login node (the system Python is 3.9), and `which` shows it comes from the Anaconda module.

!!! tip "Why inside the script?"
    - **Reproducible:** the script states exactly which software and version it needs.
    - **Self-contained:** it works no matter what you loaded in your terminal before submitting.

## 2 · A GPU job

Asking for a GPU takes one extra line, `--gres=gpu:1`. Without it your job gets no GPU, even on a GPU node.

```bash
cat > gpu_job.sh << 'EOF'
#!/bin/bash
#SBATCH --job-name=my-gpu-job
#SBATCH --partition=ONBOARDING
#SBATCH --account=onboarding
#SBATCH --reservation=onboarding
#SBATCH --gres=gpu:1
#SBATCH --cpus-per-task=8
#SBATCH --mem=16G
#SBATCH --time=00:05:00
#SBATCH --output=gpu_%j.out
hostname
nvidia-smi -L
EOF
sbatch gpu_job.sh
```

`gpu_<jobid>.out` lists the GPU your job got. Today, in the workshop partition, that is one MIG slice: one seventh of an H100 with 10 GB of memory.

| Later, with your own account | Partition | GPUs |
|---|---|---|
| Small tests, one GPU slice | `GPU-small` | H100 MIG slices |
| Full H100 GPUs | `GPU-big` | up to 4 × H100 per node |
| Biggest models | `GPU-H200` | up to 8 × H200 per node |

!!! warning "Only if you use it"
    GPUs are in high demand. Request one only for software that really runs on GPUs: PyTorch, TensorFlow, CUDA codes. A GPU does nothing for an ordinary Python, R or pandas script.

## 3 · Code in HOME, data in a workspace

Keep code and job scripts small and safe in HOME, and put big input and output files into a workspace:

```text
HOME (50 GB, backed up)                 workspace (10 TB, not backed up, expires)
~/my-first-project/                     $(ws_find my-project)/
├── process_data.py                     ├── large_data.txt
└── process_job.sh                      └── results.txt
```

Try it with the `workshop` workspace from Hands-on 2:

```bash
cp ~/hello.py $(ws_find workshop)/
ls -lh $(ws_find workshop)
```

Large files you upload from your laptop should go straight into the workspace, not into HOME. Before a workspace expires, copy the results you want to keep back to HOME or to long-term storage.

## 4 · Managing workspaces

| Task | Command |
|---|---|
| 30 more days (at most 4 times, 100 days in total) | `ws_extend workshop 30` |
| Give a colleague access | `ws_share share workshop colleague-username` |
| Who has access? | `ws_share list workshop` |
| Take access away | `ws_share unshare workshop colleague-username` |
| Expired workspaces still in the 30-day grace period | `ws_restore --list` |
| Bring one back under a new name | `ws_restore workshop workshop-restored` |
| Done? Free the space | `ws_release workshop` |

Try `ws_extend workshop 7`, then `ws_list` to see the new expiry date.

!!! danger "Before you release"
    `ws_release` gives the space back. Copy everything you want to keep to HOME first: workspaces have no backup.

!!! abstract "Read more in the amplitUDE documentation"
    - [Available software modules on amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/amplitUDE/available_modules.html)
    - [AI workloads and GPU jobs on amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software/ai_workloads_amplitude.html)
    - [Workspaces](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/general/workspace.html)
    - [Data storage concept](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/start/data_storage.html)

[Next: Quick reference](../reference.md){ .md-button .md-button--primary }
