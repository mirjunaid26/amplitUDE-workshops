# Before you start

You need three things:

- [ ] **Access to amplitUDE.** For the workshop, access is arranged on the spot, so you do not need an account beforehand. For your own research afterwards, [apply for your own account](next-steps.md#your-own-amplitude-account).
- [ ] **An SSH client.** On Linux and macOS, use the built-in terminal. On Windows, use Windows Terminal (built into Windows 10 and 11) or PuTTY.
- [ ] **Your UDE password and the OTP code of your UDE account** (two-factor authentication).

!!! warning "Off campus? Connect to the UDE VPN first"
    amplitUDE can only be reached from the UDE network. From outside, connect via the UDE VPN
    (eduVPN or Forcepoint) before logging in.

## What happens today

You log in to a **login node** and prepare your work there. You then describe your job in a
**batch script** and hand it to **Slurm**, the workload manager. Slurm runs it on a
**compute node** as soon as the resources are free.

```text
your laptop  --ssh-->  login node  --sbatch-->  Slurm  -->  compute node
```

Today all jobs run in the workshop partition `ONBOARDING`, with the account `onboarding` and the reservation `onboarding`. The scripts on this site already contain all three lines:

```bash
#SBATCH --partition=ONBOARDING
#SBATCH --account=onboarding
#SBATCH --reservation=onboarding
```

## Where your files live

| | HOME | SCRATCH (workspaces) |
|---|---|---|
| Path | `/homes/username` or `~` | `/lustre/scratch/username-NAME` |
| Size | 50 GB | 10 TB per user |
| Lifetime | Permanent | Expires, at most 100 days |
| Backup | Yes | No |
| Use for | Code, scripts, small files | Large data, job input and output |

**Rule of thumb:** code lives in HOME, data lives in a workspace.

!!! abstract "Read more in the amplitUDE documentation"
    - [Application for access](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/start/apply_access.html)
    - [Data storage concept](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/start/data_storage.html)
    - [Beginner's Guide to amplitUDE](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/start/beginners_tutorial.html)

