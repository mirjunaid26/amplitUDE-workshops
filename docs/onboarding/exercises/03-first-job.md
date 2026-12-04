<p class="kicker">Hands-on 3 · 15 minutes</p>

# Hello, cluster!

Your first Slurm job: a small Python script, tested on the login node, then run on a compute node.

## Step 1 · Create the Python script

```bash
cd ~
cat > hello.py << 'EOF'
import platform
import socket

print("=" * 40)
print("Hello from amplitUDE!")
print("=" * 40)
print("Hostname:", socket.gethostname())
print("Python:  ", platform.python_version())
print("System:  ", platform.system())
EOF
```

## Step 2 · Test it on the login node

Small tests of a few seconds are fine on the login node. Anything real goes into a job.

```bash
python3 hello.py
```

Note the hostname: it is the login node.

## Step 3 · Create the batch script

```bash
cat > run_hello.sh << 'EOF'
#!/bin/bash
#SBATCH --job-name=my-first-job
#SBATCH --partition=ONBOARDING
#SBATCH --account=onboarding
#SBATCH --reservation=onboarding
#SBATCH --time=00:05:00
#SBATCH --mem=1G
#SBATCH --cpus-per-task=1
#SBATCH --output=hello_%j.out
#SBATCH --error=hello_%j.err

echo "Job started at: $(date)"
echo "Running on node: $(hostname)"
python3 hello.py
echo "Job finished at: $(date)"
EOF
```

??? info "What do these lines mean?"
    | Option | Meaning |
    |---|---|
    | `--job-name` | A name you recognise in the queue |
    | `--partition` | Which group of nodes to run on. Today: `ONBOARDING` |
    | `--account` | Who the job is booked to. Today: `onboarding` |
    | `--reservation` | Nodes reserved for the workshop. Today: `onboarding` |
    | `--time` | Maximum run time, `HH:MM:SS`. The job is stopped when it runs out |
    | `--mem` | Memory for the job |
    | `--cpus-per-task` | Number of CPU cores |
    | `--output` / `--error` | Log files. `%j` becomes the job ID |

    The `#SBATCH` lines must come before the first real command.

    `--account` and `--reservation` are for the workshop only. With your own account later, leave them out and choose a regular partition such as `STD-l-12h`.

## Step 4 · Submit and watch the queue

```bash
chmod +x run_hello.sh
sbatch run_hello.sh
squeue -u $USER
```

Run `squeue -u $USER` again until your job disappears from the list.

| ST column | Meaning |
|---|---|
| `PD` | Pending: waiting for resources |
| `R` | Running |
| `CG` | Completing |

## Step 5 · Read the results

```bash
ls -l hello_*
cat hello_*.out
cat hello_*.err
```

Which hostname do you see now? It should be a compute node, such as `ndstd001` or `ndgpu010`, not the login node. Slurm picks the node, so your neighbour may see a different name.
The `.err` file should be empty; if not, read it first.

!!! tip "Useful extras"
    - Cancel a job: `scancel JOBID`
    - List your finished jobs: `sacct -u $USER`
    - Finished early? Change `--time` or `--mem` in `run_hello.sh` and submit again.

!!! abstract "Read more in the amplitUDE documentation"
    - [Slurm queueing system](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/general/slurm.html)
    - [amplitUDE partitions](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/amplitUDE/partitions.html)
    - [Beginner's Guide to amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/start/beginners_tutorial.html)

[Next: Threads vs. processes](04-scaling.md){ .md-button .md-button--primary }
