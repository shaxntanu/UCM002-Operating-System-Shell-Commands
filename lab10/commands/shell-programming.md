# Shell Programming with Bash

A shell script is a file containing commands that Bash runs in sequence. A Bash script
usually starts with a shebang and can use built-in commands such as `echo`, `read`, `case`,
and `for`.

## Create and run a script

For example, create `hello.sh` with this content:

```bash
#!/usr/bin/env bash
echo "Hello, students!"
echo "Today we are learning shell scripting."
```

Run it with Bash:

```bash
bash hello.sh
```

Or make it executable and run it from the current directory:

```bash
chmod u+x hello.sh
./hello.sh
```

The `./` prefix means to run the file from the current directory. See the scripts in this
lab's `scripts/` directory for complete examples.

## Read input and use variables

```bash
read -r -p "Enter your name: " name
printf 'Welcome, %s!\n' "$name"
```

`read` stores the input in a variable. Quote variable expansions when passing text to
commands so spaces remain part of the same value.

## Arithmetic and decisions

```bash
sum=$((first + second))
if (( sum % 2 == 0 )); then
    echo "The sum is even."
else
    echo "The sum is odd."
fi
```

Arithmetic expansion uses `$((...))`. A `case` statement selects among patterns, similar to
a switch statement in some other languages:

```bash
case "$choice" in
    1) echo "Monday" ;;
    2) echo "Tuesday" ;;
    *) echo "Invalid choice" ;;
esac
```

## Repeat work with a loop

```bash
for ((i = 1; i <= 5; i++)); do
    printf '%d\n' "$i"
done
```

The `fibonacci.sh` example uses a loop to update the previous two sequence values.

## Integer input

Bash arithmetic uses signed integers. The calculator and arithmetic examples in this lab
accept up to nine digits, reject other input, and guard against division by zero. Integer
division discards any fractional part.

## Examples

- [`add.sh`](../scripts/add.sh) reads and adds two integers.
- [`evenodd.sh`](../scripts/evenodd.sh) uses an `if` statement and the remainder operator.
- [`day_of_week.sh`](../scripts/day_of_week.sh) selects a label with `case`.
- [`calculator.sh`](../scripts/calculator.sh) handles four integer operations.
- [`fibonacci.sh`](../scripts/fibonacci.sh) prints a requested number of terms.
- [`compare.sh`](../scripts/compare.sh) compares two strings.
- [`vowel.sh`](../scripts/vowel.sh) classifies one letter with `case`.
