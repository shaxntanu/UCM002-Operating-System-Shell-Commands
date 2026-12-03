# Lab 10: Shell Commands and Programming

This lab collects additional command-line topics from the basic commands material and
introduces Bash scripts for input, arithmetic, decisions, loops, and string comparisons.

## Run the examples

From the repository root, run any script with Bash:

```bash
bash lab10/scripts/hello.sh
bash lab10/scripts/add.sh
bash lab10/scripts/fibonacci.sh
```

To run a script directly, first grant execute permission:

```bash
chmod u+x lab10/scripts/add.sh
./lab10/scripts/add.sh
```

## Scripts

| Script | Topic |
|--------|-------|
| `hello.sh` | Print messages |
| `greet.sh` | Read a name and greet the user |
| `add.sh` | Read and add two integers |
| `evenodd.sh` | Use a conditional and remainder |
| `day_of_week.sh` | Select a result with `case` |
| `calculator.sh` | Integer calculator with divide-by-zero handling |
| `fibonacci.sh` | Generate a bounded Fibonacci sequence with a loop |
| `compare.sh` | Compare two strings |
| `vowel.sh` | Use `case` to classify one character |

## Files

- [Additional shell commands](commands/shell-commands.md) - `expr`, `locate`, `type`, Vim, command chaining, help, and navigation
- [Shell programming guide](commands/shell-programming.md) - script structure and control flow
- [scripts](scripts/) - runnable examples from the supplied lab material
