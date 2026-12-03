# Set Up and Compile a C Program

This guide covers the terminal and compiler steps used by the process examples in this lab.
The commands target Ubuntu or another Debian-based Linux distribution.

## Check for GCC

```bash
gcc --version
```

If the command is unavailable, install the compiler and standard build tools:

```bash
sudo apt update
sudo apt install build-essential
```

Package installation requires administrator access and an internet connection. Skip it when
GCC is already installed.

## Create a source file

Open a terminal. In Ubuntu's desktop environment, `Ctrl+Alt+T` usually opens one. Move to
the directory where you want to keep the lab files, then create a C source file with Nano:

```bash
mkdir -p fork_lab
cd fork_lab
nano hello.c
```

Enter this program:

```c
#include <stdio.h>

int main(void)
{
    puts("Hello Students");
    return 0;
}
```

In Nano, press `Ctrl+O`, press `Enter` to save, then press `Ctrl+X` to return to the
terminal.

## Compile and run

```bash
gcc hello.c -o hello
./hello
```

`gcc` compiles the source file, `-o hello` names the executable `hello`, and `./hello`
runs that executable from the current directory. A successful run prints:

```text
Hello Students
```

Use the same pattern for the process examples, for example:

```bash
gcc fork_example.c -o fork_example
./fork_example
```
