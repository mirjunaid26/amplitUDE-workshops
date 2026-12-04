# Quick reference

## Log in

```bash
ssh -t username@login.hpc.uni-due.de ssh amplitude
```

## Workspaces

| Task | Command |
|---|---|
| Create a workspace for 30 days | `ws_allocate -r 7 -m your.email@uni-due.de NAME 30` |
| Print its path | `ws_find NAME` |
| Go into it | `cd $(ws_find NAME)` |
| List your workspaces | `ws_list` |
| Extend by 30 days | `ws_extend NAME 30` |

## Slurm jobs

| Task | Command |
|---|---|
| Submit a job | `sbatch script.sh` |
| Your jobs in the queue | `squeue -u $USER` |
| Cancel a job | `scancel JOBID` |
| Your finished jobs | `sacct -u $USER` |

## The #SBATCH lines you will use most

| Option | Example | Meaning |
|---|---|---|
| `--partition` | `ONBOARDING` (today) | Which group of nodes |
| `--account` | `onboarding` (today) | Who the job is booked to |
| `--reservation` | `onboarding` (today) | Nodes reserved for the workshop |
| `--time` | `01:00:00` | Maximum run time; the job stops when it is reached |
| `--mem` | `16G` | Memory per node |
| `--cpus-per-task` | `8` | Cores for one program's threads (OpenMP, NumPy, multiprocessing) |
| `--ntasks` | `8` | Processes started by Slurm (MPI) |
| `--gres` | `gpu:1` | One GPU, on GPU partitions only |
| `--output` / `--error` | `job_%j.out` | Log files; `%j` is the job ID |

## Software modules

| Task | Command |
|---|---|
| What is available? | `module avail` |
| Load a module | `module load NAME` |
| What is loaded? | `module list` |
| Unload a module | `module unload NAME` |

## Storage

| Task | Command |
|---|---|
| HOME usage (50 GB quota) | `quota -s -f /homes/$USER` |
| Size of everything here | `du -sh *` |

## Copy files between your laptop and amplitUDE

Run these **on your laptop**. Transfers go through the gateway and need an SSH key stored in the
UDE SelfCare Portal (Security › SSH-keys).

```bash
scp data.csv username@gateway.amplitude.uni-due.de:~/
rsync -av results/ username@gateway.amplitude.uni-due.de:~/results/
```

## Documentation

| Topic | Page |
|---|---|
| Access and login | [access_login.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/start/access_login.html) |
| Data transfer | [data_transfer.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/general/data_transfer.html) |
| Data storage | [data_storage.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/start/data_storage.html) |
| Workspaces | [workspace.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/general/workspace.html) |
| Slurm queueing system | [slurm.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/general/slurm.html) |
| amplitUDE partitions | [partitions.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/amplitUDE/partitions.html) |
| Available software modules | [available_modules.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/amplitUDE/available_modules.html) |
| Python environments on amplitUDE | [python_amplitude.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software/python_amplitude.html) |
| AI workloads and GPU jobs | [ai_workloads_amplitude.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software/ai_workloads_amplitude.html) |
| Parallelization | [parallelization.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/software_development/parallelization.html) |
| amplitUDE hardware | [amplitude_hardware.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/amplitUDE/amplitude_hardware.html) |
| FAQ | [faq.html](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/faqs/faq.html) |
