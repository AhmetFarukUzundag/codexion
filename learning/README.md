# learning/ — trial and error playground

> These files are **not part of the codexion project**.
> They are small experiments I wrote while learning threads, mutexes,
> condition variables and heaps. They are not norm-checked and some of
> them use global variables on purpose (forbidden in the real project).
> The Makefile at the root does **not** compile them.

## Files

| File | Topic | What you should see |
| :--- | :--- | :--- |
| `01_deadlock.c` | Two mutexes locked in opposite order | Program freezes (Ctrl+C) |
| `02_race_condition.c` | Shared variable without a mutex | `Final number: 1` instead of 2 |
| `03_mutex_counter.c` | Check + change inside one lock | `500` |
| `04_condition_variable.c` | `pthread_cond_wait` / `pthread_cond_signal` | `Package received!` |
| `05_min_heap.c` | Min-heap with an int array | `1 2 3 5 7 8 9` |
| `06_dongle_draft.c` | First draft of take / release dongle | Does not compile (reference only) |

## How to run

```bash
cd learning
cc -Wall -Wextra -pthread 01_deadlock.c -o test && ./test
```

Replace the file name to try the others.

## Allowed external functions (from the subject)

```
pthread_create, pthread_join,
pthread_mutex_init, pthread_mutex_lock, pthread_mutex_unlock, pthread_mutex_destroy,
pthread_cond_init, pthread_cond_wait, pthread_cond_timedwait,
pthread_cond_signal, pthread_cond_broadcast, pthread_cond_destroy,
gettimeofday, clock_gettime, usleep, write, malloc, free,
printf, fprintf, strcmp, strlen, atoi, memset
```

## Key lessons

1. **Deadlock** — lock resources in the same order everywhere.
2. **Race condition** — every shared variable needs a mutex.
3. **Check and change together** — do both inside the same lock.
4. **Condition variables** — always wait inside a `while` loop.
5. **Initialize / destroy** — every mutex and cond must be initialized before use and destroyed after.
