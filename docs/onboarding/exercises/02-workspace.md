<p class="kicker">Hands-on 2 · 10 minutes</p>

# Your own workspace

Workspaces are your space for data on the SCRATCH file system: 10 TB per user, fast, but
**not backed up**, and they **expire**.

Create a workspace called `workshop` for 30 days, with an email reminder 7 days before it expires
(replace the address first):

```bash
ws_allocate -r 7 -m your.email@uni-due.de workshop 30
```

Check it, change into it, and go back:

```bash
ws_list
cd $(ws_find workshop)
pwd
cd ~
```

`pwd` should print a path under `/lustre/scratch/`. `ws_list` shows when your workspace expires.

## Bonus: reminders for all future workspaces

Edit the address, then paste the whole box:

```bash
cat > ~/.ws_user.conf << 'EOF'
mail: your.email@uni-due.de
reminder: 7
EOF
```

## Workspace lifecycle

| Step | Command | Rule |
|---|---|---|
| Create | `ws_allocate NAME DAYS` | You choose the lifetime |
| Extend | `ws_extend NAME DAYS` | Up to 4 times, at most 100 days in total |
| Expired? | `ws_restore` | Recoverable for 30 days, then deleted |

!!! warning "Workspaces are not backed up"
    Copy important results to HOME or to long-term storage before your workspace expires.

!!! abstract "Read more in the amplitUDE documentation"
    - [Workspaces](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/general/workspace.html)
    - [Data storage concept](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/start/data_storage.html)

[Next: Hello, cluster!](03-first-job.md){ .md-button .md-button--primary }
