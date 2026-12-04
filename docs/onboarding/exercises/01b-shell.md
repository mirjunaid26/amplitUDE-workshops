<p class="kicker">Hands-on 1b · 10 minutes</p>

# Shell warm-up

Create a project folder and practise the basic file commands:

```bash
mkdir -p ~/my-first-project
cd ~/my-first-project
echo "My first line on amplitUDE" > notes.txt
cat notes.txt
cp notes.txt backup.txt
mv backup.txt old-notes.txt
ls -lh
```

Now delete the copy and go back to your HOME:

```bash
rm old-notes.txt
ls -lh
cd ~
```

!!! danger "rm has no undo"
    There is no recycle bin. Check twice before deleting.

!!! tip "Work faster"
    Press ++tab++ to complete file and directory names, and ++arrow-up++ to repeat earlier commands.
    ++ctrl+c++ stops a running command.

## The commands you just used

| Command | What it does |
|---|---|
| `pwd` | Show where you are |
| `ls -lh` | List files with sizes and dates |
| `cd DIR` · `cd ..` · `cd ~` | Go into a directory · one level up · back to HOME |
| `mkdir -p DIR` | Create a directory, parents included |
| `cat FILE` · `less FILE` | Show a file · scroll through it (++q++ quits) |
| `cp A B` · `mv A B` · `rm FILE` | Copy · rename or move · delete |
| `nano FILE` | Edit a file (++ctrl+o++ saves, ++ctrl+x++ exits) |

[Next: Your own workspace](02-workspace.md){ .md-button .md-button--primary }
