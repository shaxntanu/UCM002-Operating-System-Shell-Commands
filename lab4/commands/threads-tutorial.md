# Threads Tutorial

This tutorial walks through understanding threads step-by-step with simple examples from the Threads PDF.

## What is a Thread?

A thread is like a worker. A program can have one worker or many workers. If we create two workers, both can do different jobs.

```
      PROGRAM
         |
    ---------------
    |             |
Worker 1      Worker 2
Thread 1      Thread 2
```

---

## STEP 1 - Normal C Program

Before threads, let's have a normal program.

**File:** `normal.c`

```c
#include <stdio.h>

int main()
{
    printf("Hello\n");
    return 0;
}
```

**Compile:**
```bash
gcc normal.c -o normal
```

**Run:**
```bash
./normal
```

**Output:**
```
Hello
```

This is a normal C program. Now let's make a worker called a thread.

---

## STEP 2 - Create Our FIRST Thread

**File:** `thread1.c`

```c
#include <stdio.h>
#include <pthread.h>

void *work(void *arg)
{
    printf("I am a thread\n");
    return NULL;
}

int main()
{
    pthread_t t;
    pthread_create(&t, NULL, work, NULL);
    pthread_join(t, NULL);
    return 0;
}
```

**Compile:**
```bash
gcc thread1.c -o thread1 -pthread
```

**Run:**
```bash
./thread1
```

**Output:**
```
I am a thread
```

---

## STEP 3 - 3 Things to Note Down

### 1. `#include <pthread.h>`
**Role:** This library gives us the facilities to create threads.

### 2. `pthread_t t;`
**Role:** `t` is a variable that represents our thread.

### 3. `pthread_create(&t, NULL, work, NULL);`
**Role:** This is the command that creates the thread.

---

## STEP 4 - work()

```c
void *work(void *arg)
{
    printf("I am a thread\n");
    return NULL;
}
```

**Role:** This is the job of our worker.

```
Thread
  |
  ↓
work()
  |
  ↓
"I am a thread"
```

So whenever the thread starts, it runs `work()`.

---

## STEP 5 - pthread_join()

```c
pthread_join(t, NULL);
```

**Role:** `join` means **wait**.

Simple example:

```
Main program
  |
  |---- "Worker, do your job."
  |
  ↓
Worker
  |
  |---- working
  |
  ↓
finished
  |
  ↓
Main continues
```

So:
- `pthread_create()` means: **Start the worker**
- `pthread_join()` means: **Wait for the worker**

```
CREATE = START
JOIN = WAIT
```

---

## STEP 6 - Now Make the Thread Print Numbers

Change `printf("I am a thread\n");` to:

```c
printf("1\n");
printf("2\n");
printf("3\n");
printf("4\n");
printf("5\n");
```

**Complete program:** `thread1_numbers.c`

```c
#include <stdio.h>
#include <pthread.h>

void *work(void *arg)
{
    printf("1\n");
    printf("2\n");
    printf("3\n");
    printf("4\n");
    printf("5\n");
    return NULL;
}

int main()
{
    pthread_t t;
    pthread_create(&t, NULL, work, NULL);
    pthread_join(t, NULL);
    return 0;
}
```

**Run:**
```bash
./thread1_numbers
```

**Output:**
```
1
2
3
4
5
```

The main program created a worker. The worker printed 1 to 5.

---

## STEP 7 - Make TWO Threads

Earlier we had one worker. Now let's hire two workers.

**File:** `two.c`

```c
#include <stdio.h>
#include <pthread.h>

void *work1(void *arg)
{
    printf("Worker 1\n");
    return NULL;
}

void *work2(void *arg)
{
    printf("Worker 2\n");
    return NULL;
}

int main()
{
    pthread_t t1, t2;
    pthread_create(&t1, NULL, work1, NULL);
    pthread_create(&t2, NULL, work2, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}
```

**Compile:**
```bash
gcc two.c -o two -pthread
```

**Run:**
```bash
./two
```

**Possible output:**
```
Worker 1
Worker 2
```

---

## STEP 8 - Representation of TWO Threads Using a Picture

```
      MAIN PROGRAM
           |
    -------------------
    |                 |
    ↓                 ↓
THREAD 1          THREAD 2
    |                 |
    ↓                 ↓
 work1()           work2()
    |                 |
    ↓                 ↓
 Worker 1          Worker 2
```

Then point to:

```c
pthread_create(&t1, NULL, work1, NULL);
```
**Role:** Create worker 1.

And:

```c
pthread_create(&t2, NULL, work2, NULL);
```
**Role:** Create worker 2.

---

## STEP 9 - Simple Example

Each thread has a different job.

**Thread 1** → print "Hello"  
**Thread 2** → print "Goodbye"

**File:** `hello_goodbye.c`

```c
#include <stdio.h>
#include <pthread.h>

void *hello(void *arg)
{
    printf("Hello\n");
    return NULL;
}

void *bye(void *arg)
{
    printf("Goodbye\n");
    return NULL;
}

int main()
{
    pthread_t t1, t2;
    pthread_create(&t1, NULL, hello, NULL);
    pthread_create(&t2, NULL, bye, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}
```

**Output:**
```
Hello
Goodbye
```

or potentially:

```
Goodbye
Hello
```

---

## STEP 10 - WHY Order Can Change

This is a very important concept.

We created two workers. But we didn't tell Ubuntu which worker should go first.

So Ubuntu decides.

It might do:
- Thread 1
- Thread 2

or:
- Thread 2
- Thread 1

**This is the job of the Operating System Scheduler.**

You can tell students:
**The OS decides which thread gets CPU time.**

---

## STEP 11 - Simple Counting Example

Now make the threads do slightly different work.

**File:** `counting.c`

```c
#include <stdio.h>
#include <pthread.h>

void *one(void *arg)
{
    for(int i = 1; i <= 5; i++)
    {
        printf("Thread 1: %d\n", i);
    }
    return NULL;
}

void *two(void *arg)
{
    for(int i = 6; i <= 10; i++)
    {
        printf("Thread 2: %d\n", i);
    }
    return NULL;
}

int main()
{
    pthread_t t1, t2;
    pthread_create(&t1, NULL, one, NULL);
    pthread_create(&t2, NULL, two, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    return 0;
}
```

**Possible output:**
```
Thread 1: 1
Thread 1: 2
Thread 1: 3
Thread 1: 4
Thread 1: 5
Thread 2: 6
Thread 2: 7
Thread 2: 8
Thread 2: 9
Thread 2: 10
```

But it could also be mixed:
```
Thread 1: 1
Thread 2: 6
Thread 1: 2
Thread 2: 7
Thread 2: 8
Thread 1: 3
...
```

**Explanation:**
Both threads are independent workers. The OS decides when each one gets CPU time.

---

## What is void *arg?

It is a mechanism that allows us to pass information to the thread.

For example:
```c
void *work(void *arg)
```

can simply be understood as the **standard format of a pthread function**.

---

## ONE Template You Should Be Aware Of:

```c
#include <stdio.h>
#include <pthread.h>

void *work(void *arg)
{
    // job of thread
    return NULL;
}

int main()
{
    pthread_t t;
    pthread_create(&t, NULL, work, NULL);
    pthread_join(t, NULL);
    return 0;
}
```

**Explanation:**

```
pthread_t
   ↓
Make a thread variable

pthread_create()
   ↓
Create the thread

work()
   ↓
Thread's job

pthread_join()
   ↓
Wait for thread
```

---

## Summary

| Concept | Meaning |
|---------|---------|
| `pthread_create()` | Start the worker |
| `pthread_join()` | Wait for the worker |
| `CREATE` | START |
| `JOIN` | WAIT |

**Key Points:**
1. Threads are like workers that can run concurrently
2. `#include <pthread.h>` provides thread facilities
3. `pthread_t t` declares a thread variable
4. `pthread_create()` starts a thread
5. `pthread_join()` waits for a thread to finish
6. Thread function format: `void *work(void *arg)`
7. The OS scheduler controls thread execution order
8. Output order from multiple threads is unpredictable
9. Always compile with `-pthread` flag

