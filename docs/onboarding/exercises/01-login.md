<p class="kicker">Hands-on 1 · 15 minutes</p>

# Check your login

Logging in goes in two hops: first to the jump host `login.hpc.uni-due.de`, then to the amplitUDE login nodes.

Run this **on your laptop**, with `username` replaced by your UDE ID:

```bash
ssh -t username@login.hpc.uni-due.de ssh amplitude
```

1. Enter your UDE password. Nothing is shown while you type: that is normal.
2. Enter the OTP code of your UDE account.

Then check where you are:

```bash
hostname
pwd
ls
```

You should see a login node, such as `login2` or `login3`, and your HOME directory, `/homes/username`.
**Stay logged in** for the next exercises.

??? note "Windows with PuTTY"
    - Host name: `login.hpc.uni-due.de`
    - Port: `22`
    - Connection type: SSH

    After logging in, type `ssh amplitude` to reach the cluster.

??? question "It does not work?"
    - **Connection timed out:** are you off campus without the UDE VPN?
    - **Permission denied:** check your username (your UDE ID) and password.
    - **OTP rejected:** codes are only valid for a short time; wait for a fresh one.

    Raise your hand: helpers are walking around.

!!! abstract "Read more in the amplitUDE documentation"
    - [Access and login](https://escience-wissr.gitpages.uni-due.de/hpc-support/content/start/access_login.html)

[Next: Shell warm-up](01b-shell.md){ .md-button .md-button--primary }
