# Additional Shell Commands

The terminal is where commands are entered. The shell reads and executes them. Some
commands are built into the shell; others are separate programs.

## Identify a command

```bash
type cd
type mkdir
```

`cd` must change the current directory of the running shell, so shells provide it as a
built-in. `mkdir` is normally an external program. `type` reports how the current shell
resolves a command; some commands, such as `echo` and `pwd`, can have both built-in and
external implementations.

## Evaluate a simple expression

```bash
expr 5 + 3
expr 8 % 2
```

`expr` prints the result. Put spaces between values and operators. In Bash scripts,
arithmetic expansion such as `$((5 + 3))` is usually more convenient; examples are in
[shell-programming.md](shell-programming.md).

## Find files by name

```bash
locate bash
```

`locate` searches a filename database, so results depend on the database being installed and
recently updated. The command may be unavailable on some Linux installations.

## Run commands conditionally or in sequence

```bash
mkdir first; cd first; touch file.txt
mkdir project && cd project
cd missing-directory || echo "Directory not found"
```

- `;` runs the next command after the previous one, whether it succeeded or failed.
- `&&` runs the next command only when the previous command succeeds.
- `||` runs the next command only when the previous command fails.

The `echo -n "text"` form prints text without a trailing newline. For formatted output in
scripts, `printf` gives more predictable results across shells.

`touch file.txt` creates an empty file when it does not exist. If it already exists, `touch`
updates its modification time.

## Search the manual and shell help

```bash
man ls
help cd
```

Use `q` to leave a manual page. `help` describes shell built-ins; see Lab 1's
[manual pages guide](../../lab1/commands/man.md) for more examples.

## Check network reachability

```bash
ping -c 4 google.com
```

`ping` sends network echo requests and reports replies. The `-c 4` option limits this
example to four requests. Without a count, use `Ctrl+C` to stop it. Results depend on
network access and the destination's policy.

## Edit a file in Vim

Start Vim with a filename, for example `vim notes.txt`. Press `Esc` to return to command
mode before using these keys:

| Key or command | Action |
|----------------|--------|
| `i` | Insert before the cursor |
| `a` | Append after the cursor |
| `x` | Delete the character under the cursor |
| `dd` | Delete the current line |
| `yy` | Copy the current line |
| `p` | Paste after the cursor or line |
| `:w` | Save |
| `:q` | Quit if there are no unsaved changes |
| `:wq` or `ZZ` | Save and quit |
| `:q!` | Quit without saving changes |

## Current and parent directories

- `.` refers to the current directory.
- `..` refers to its parent directory.

```bash
ls .
cd ..
cp file.txt ..
```

## End a shell session or shut down Linux

```bash
exit
logout
```

`exit` closes the current shell. `logout` ends a login shell. To shut down a Linux system,
`sudo shutdown now` requests an immediate system shutdown and requires administrator access.
Use it only when you intend to power off that system.

Related commands already documented elsewhere in this repository:

- [`chmod` and symbolic permissions](../../lab3/commands/chmod.md)
- [`mkdir` options](../../lab3/commands/mkdir.md)
- [Navigation and paths](../../lab1/README.md)

The symbolic permission examples from the lab material are:

```bash
chmod u+x filename
chmod g-w filename
chmod o+r filename
chmod a-x filename
```
