# fork() System Call Tutorial

This tutorial walks through understanding fork() step-by-step with simple examples from the Fork PDF.

## Tutorial Steps

### Step 1: First C Program

Create a simple hello program:

```c
#include <stdio.h>

int main()
{
    printf("Hello Students\n");
    return 0;
}
```

**Compile:**
```bash
gcc hello.c -o hello
```

**Run:**
```bash
./hello
```

**Output:**
```
Hello Students
```

---

### Step 2: First fork() Program

**File:** `fork1.c`

```c
#include <stdio.h>
#include <unistd.h>

int main()
{
    printf("Before fork\n");
    fork();
    printf("After fork\n");
    return 0;
}
```

**Compile:**
```bash
gcc fork1.c -o fork1
```

**Run:**
```bash
./fork1
```

**Output:**
```
Before fork
After fork
After fork
```

**Why?**
- `printf("Before fork\n");` is executed **once** before the process is duplicated
- `fork();` creates a child process
- Now we have **two processes**: Parent and Child
- Both continue from the next statement: `printf("After fork\n");`
- Therefore "After fork" appears **twice**

**Important:** The child does NOT start executing `main()` from the beginning. The child continues from the point where `fork()` returns.

---

### Step 3: fork() Return Value

**File:** `fork2.c`

```c
#include <stdio.h>
#include <unistd.h>

int main()
{
    int pid;
    pid = fork();
    if (pid == 0)
    {
        printf("I am Child\n");
    }
    else
    {
        printf("I am Parent\n");
    }
    return 0;
}
```

**Compile:**
```bash
gcc fork2.c -o fork2
```

**Run:**
```bash
./fork2
```

**Possible output:**
```
I am Parent
I am Child
```

**Or:**
```
I am Child
I am Parent
```

**Why the order varies?**
The order is not fixed because the operating system scheduler decides which process runs first.

**Return values of fork():**
```
fork() returns:
    |
    ├─ Parent: pid > 0 (child's PID)
    ├─ Child:  pid == 0
    └─ Error:  pid < 0 (process creation failed)
```

---

### Step 4: Process IDs (PID)

**File:** `pid.c`

```c
#include <stdio.h>
#include <unistd.h>

int main()
{
    int pid = fork();
    if (pid == 0)
    {
        printf("I am Child\n");
        printf("My PID = %d\n", getpid());
    }
    else
    {
        printf("I am Parent\n");
        printf("My PID = %d\n", getpid());
    }
    return 0;
}
```

**Compile:**
```bash
gcc pid.c -o pid
```

**Run:**
```bash
./pid
```

**Possible output:**
```
I am Parent
My PID = 5000
I am Child
My PID = 5001
```

**Note:** The actual numbers will be different. Every process running in Linux has a unique process ID.

---

### Step 5: Parent Process ID (PPID)

**File:** `ppid.c`

```c
#include <stdio.h>
#include <unistd.h>

int main()
{
    int pid = fork();
    if (pid == 0)
    {
        printf("Child PID = %d\n", getpid());
        printf("Parent PID = %d\n", getppid());
    }
    else
    {
        printf("Parent PID = %d\n", getpid());
    }
    return 0;
}
```

**Functions:**
- `getpid()` = my own PID
- `getppid()` = my parent's PID

---

### Step 6: wait() System Call

**File:** `wait.c`

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int pid = fork();
    if (pid == 0)
    {
        printf("Child is running\n");
    }
    else
    {
        wait(NULL);
        printf("Parent is running\n");
    }
    return 0;
}
```

**Compile:**
```bash
gcc wait.c -o wait
```

**Run:**
```bash
./wait
```

**Output:**
```
Child is running
Parent is running
```

**Explanation:**
`wait(NULL);` means: Parent waits until the child finishes.

The parent doesn't automatically wait for the child. Without `wait()`, the parent and child run concurrently and the order is unpredictable.

---

### Step 7: Process Tree Problem

**File:** `fork_tree.c`

```c
#include <stdio.h>
#include <unistd.h>

int main()
{
    fork();
    fork();
    printf("Hello\n");
    return 0;
}
```

**Question:** How many times will "Hello" be printed?

**Answer:**
- 2 forks
- Therefore: 2² = 4 processes
- Output:
  ```
  Hello
  Hello
  Hello
  Hello
  ```

**Process Tree:**
```
         P
        / \
       P   C
      / \ / \
     P  C C  C
```

Each process prints "Hello" once, so we get 4 lines.

---

## Summary

| fork() return | Process |
|---------------|---------|
| pid > 0       | Parent  |
| pid == 0      | Child   |
| pid < 0       | Error   |

**Key Concepts:**
1. `fork()` creates a child process by duplicating the parent
2. Both processes continue from the `fork()` call, not from `main()`
3. The return value differs: parent gets child's PID, child gets 0
4. Both processes run concurrently; order is unpredictable
5. Use `wait()` to make parent wait for child to finish
6. Multiple `fork()` calls create a process tree: n forks → 2ⁿ processes

