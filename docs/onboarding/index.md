# Getting Started on amplitUDE

**Hands-on exercises for the amplitUDE onboarding workshop**

:material-calendar: Monday, 7 December 2026 · 13:00–16:30<br>
:material-map-marker: Room SH 312, Schützenbahn 70, 45127 Essen<br>
:material-account-group: Junaid Mir · Hubertus van Dam · ZIM, University of Duisburg-Essen

This site has every command and script you need during the workshop, ready to copy.

You do not need to type anything from the slides.

[:material-file-pdf-box: Download the slides (PDF, 25 MB)](files/amplitUDE-onboarding-slides.pdf){ .md-button }


## How to use this site

Every grey code box has a **copy button** in its top-right corner. Click it, then paste into your terminal on amplitUDE.

Most boxes that create a file look like this:

```bash
cat > example.txt << 'EOF'
Everything between the first and the last line ends up in the file.
EOF
```

Paste the **whole box**, including the last line `EOF`, and the file is written for you. No editor needed.

!!! tip "Pasting into a terminal"
    | System | Paste with |
    |---|---|
    | Linux | ++ctrl+shift+v++ |
    | macOS | ++cmd+v++ |
    | Windows Terminal | ++ctrl+v++ or right-click |
    | PuTTY | right-click |

    If a pasted command seems to do nothing, press ++enter++ once more.

!!! note "Placeholders"
    Replace `username` with your UDE ID and `your.email@uni-due.de` with your address.
    On the reference page, `NAME` and `JOBID` stand for your own workspace name and job number.

## The exercises

| # | Exercise | Time | You learn to |
|---|---|---|---|
| 1 | [Check your login](exercises/01-login.md) | 15 min | Connect to amplitUDE with SSH and 2FA |
| 1b | [Shell warm-up](exercises/01b-shell.md) | 10 min | Move around and handle files in the Linux shell |
| 2 | [Your own workspace](exercises/02-workspace.md) | 10 min | Get space for data on SCRATCH |
| 3 | [Hello, cluster!](exercises/03-first-job.md) | 15 min | Write, submit, monitor and read a Slurm job |
| 4 | [Threads vs. processes](exercises/04-scaling.md) | 20 min | Run OpenMP and MPI programs on several cores |

Start with [Before you start](before-you-start.md).
