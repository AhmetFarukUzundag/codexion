*This project has been created as part of the 42 curriculum by auzundag.*

# Codexion

## Description

**Codexion** is a multithreaded resource-arbitration and scheduling simulation written in C using POSIX threads (`pthreads`). Inspired by Edsger Dijkstra's Dining Philosophers problem, the project models `N` concurrent coders seated around a circular workspace who share `N` USB dongles—one placed between each adjacent pair of coders.

The goal of the simulation is to coordinate access to shared hardware resources under strict real-time constraints without deadlocks, starvation, or data races:

* To compile code, a coder must acquire **both** adjacent USB dongles.
* Each coder continuously cycles through three phases: **compiling**, **debugging**, and **refactoring**.
* If a coder does not begin compiling within `time_to_burnout` milliseconds from the start of the simulation (or from the start of their previous compilation), they burn out and the simulation halts immediately.
* Whenever a coder finishes compiling and releases their dongles, each dongle enters a mandatory cooldown period (`dongle_cooldown` ms) before another coder can claim it.
* Contention for each dongle is arbitrated by an independent binary min-heap priority queue supporting both **FIFO** (First In, First Out) and **EDF** (Earliest Deadline First) scheduling policies.

---

## Instructions

### Compilation

Compile the project from the root of the repository using the `Makefile`:

```bash
make
```

Available build rules:

* `make` / `make all` — Compiles the `codexion` binary using `cc -Wall -Wextra -Werror -pthread`.
* `make clean` — Removes intermediate object files (`obj/`).
* `make fclean` — Removes object files and the `codexion` executable.
* `make re` — Rebuilds the project from scratch (`fclean` followed by `all`).

### Execution

Run the binary with all 8 required arguments:

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

#### Parameters

| Argument | Validation Rule | Description |
| :--- | :--- | :--- |
| `number_of_coders` | Positive integer (`>= 1`) | Number of coder threads and shared USB dongles in the ring. |
| `time_to_burnout` | Positive integer (`>= 1` ms) | Maximum time allowed between compilation starts before burnout. |
| `time_to_compile` | Positive integer (`>= 1` ms) | Duration a coder holds both dongles while compiling. |
| `time_to_debug` | Positive integer (`>= 1` ms) | Duration of the debugging phase after releasing dongles. |
| `time_to_refactor` | Positive integer (`>= 1` ms) | Duration of the refactoring phase before requesting dongles again. |
| `number_of_compiles_required` | Positive integer (`>= 1`) | Simulation stops cleanly once every coder reaches this compile count. |
| `dongle_cooldown` | Non-negative integer (`>= 0` ms) | Cooldown duration after release before a dongle can be reacquired. |
| `scheduler` | `"fifo"` or `"edf"` | Priority policy used by each dongle's min-heap wait queue. |

#### Usage Examples

```bash
# 4 coders under EDF scheduling with 150 ms dongle cooldown (completes all 5 compiles)
./codexion 4 800 200 10 10 5 150 edf

# 5 coders under FIFO scheduling with 50 ms cooldown
./codexion 5 800 200 200 200 3 50 fifo

# Single coder edge case (only 1 dongle exists; burns out around 800 ms)
./codexion 1 800 200 200 200 5 50 fifo
```

#### Log Format

State transitions are printed to standard output in the format `<timestamp_ms> <coder_id> <event>`:

```text
0 1 has taken a dongle
0 1 has taken a dongle
0 1 is compiling
200 1 is debugging
210 1 is refactoring
```

---

## Blocking Cases Handled

### 1. Deadlock Prevention and Coffman's Conditions

According to Coffman's conditions, a deadlock can occur only when **Mutual Exclusion**, **Hold and Wait**, **No Preemption**, and **Circular Wait** hold simultaneously. Because dongles are non-preemptible and mutually exclusive by design, this implementation prevents deadlocks by structurally eliminating **Circular Wait**:

* **Global Lock Ordering (`src/sim/dongle.c`):** In `acquire_dongles()`, every coder compares the IDs of `left_dongle` and `right_dongle` and enforces an ascending acquisition order (`first->id < second->id`). Even the last coder in the ring (`coder N`, seated between dongle `N - 1` and dongle `0`) acquires dongle `0` before dongle `N - 1`, making a cyclic wait dependency impossible.
* **Initial Wave Staggering (`src/sim/coder.c`):** Even-numbered coders (`coder->id % 2 == 0`) yield briefly (`usleep(1000)`) at thread startup. This separates neighboring threads into alternating acquisition waves at `t = 0 ms`, avoiding symmetric contention on adjacent dongles.
* **Single-Coder Edge Case (`run_single_coder`):** When `number_of_coders == 1`, the coder acquires its single dongle and waits passively until the monitor detects burnout, avoiding an indefinite wait for a non-existent second dongle.

### 2. Starvation Prevention (`FIFO` and `EDF` Min-Heap Arbitration)

Each dongle maintains its own binary min-heap (`t_heap` in `src/heap/`) so waiting threads are served in a deterministic, bounded order rather than relying on arbitrary OS thread wake-up scheduling:

* **FIFO (`fifo`):** Each request is stamped with a monotonically increasing per-dongle `ticket_counter` (`arrival_order`). The oldest waiting request stays at the root of the heap, guaranteeing bounded wait times.
* **EDF (`edf`):** Each request is keyed by the coder's exact burnout deadline (`last_compile_start + time_to_burnout`), with `arrival_order` used as a deterministic tie-breaker. Coders closest to burning out are prioritized ahead of neighbors with fresher deadlines.

### 3. Cooldown Handling Without Busy-Waiting

When `release_dongles()` frees a dongle, it sets `dongle->cooldown_until = get_time_ms() + dongle_cooldown` and broadcasts on `dongle->cond`. In `take_one_dongle()`, if the dongle is unheld and the calling coder sits at the root of `wait_queue` while `get_time_ms() < dongle->cooldown_until`, `is_dongle_ready()` flags `timed = 1`. The thread converts `cooldown_until` into an absolute `struct timespec` and suspends via `pthread_cond_timedwait()`, waking up at cooldown expiration without spinning CPU cycles.

### 4. Precise Burnout Detection

A dedicated monitor thread (`monitor_routine()` in `src/sim/monitor.c`) scans all coders roughly every `1 ms` (`usleep(1000)`). For each coder, `check_coder_burnout()` reads `last_compile_start` under `state_mutex` and checks `(get_time_ms() - last_compile) >= time_to_burnout`. This polling cadence ensures burnout events are detected and printed well within the `10 ms` tolerance required by the subject, immediately setting `stop_flag = 1` and waking all blocked threads via `wake_all_dongles()`.

### 5. Log Serialization

All output goes through `print_log()` (`src/sim/utils.c`), which acquires `sim->log_mutex` before checking `is_sim_stopped(sim)` and calling `printf()`. Serializing output through a single mutex ensures log lines never interleave mid-line and prevents any coder from emitting state logs after a burnout or completion stop has been recorded.

---

## Thread Synchronization Mechanisms

### Primitives Overview

The implementation uses standard POSIX mutexes (`pthread_mutex_t`) and condition variables (`pthread_cond_t`) rather than busy-wait spinlocks:

| Primitive | Count | Protected Data / Responsibility |
| :--- | :--- | :--- |
| `dongle->mutex` (`pthread_mutex_t`) | `N` (1 per dongle) | Guards `is_taken`, `cooldown_until`, `ticket_counter`, and `wait_queue` (`t_heap`). |
| `dongle->cond` (`pthread_cond_t`) | `N` (1 per dongle) | Blocks waiting coders (`pthread_cond_wait` / `pthread_cond_timedwait`) and wakes them on dongle release or simulation shutdown. |
| `coder->state_mutex` (`pthread_mutex_t`) | `N` (1 per coder) | Protects `last_compile_start` and `compile_count` against concurrent access. |
| `sim->log_mutex` (`pthread_mutex_t`) | `1` (global) | Serializes `printf` output and atomically coordinates final log cutoff with `stop_flag`. |
| `sim->stop_mutex` (`pthread_mutex_t`) | `1` (global) | Synchronizes reads (`is_sim_stopped`) and writes (`set_sim_stopped`) on `sim->stop_flag`. |

### Example 1: Preventing Race Conditions on Shared State

* **Coder Timing & Counters (`coder->state_mutex`):** While a coder updates `last_compile_start` and `compile_count` inside `compile_phase()`, the monitor thread concurrently reads those same fields in `check_coder_burnout()` and `check_all_compiled()`, and neighbor threads read `last_compile_start` in `enqueue_request()` to compute EDF deadlines. Locking `coder->state_mutex` around every read and write eliminates torn reads and data races.
* **Single-Pass Cooldown Check (`dongle->mutex`):** Inside `take_one_dongle()`, `is_dongle_ready()` inspects `dongle->is_taken`, `heap_peek(&dongle->wait_queue, &top)`, and `get_time_ms() < dongle->cooldown_until` while holding `dongle->mutex`. Evaluating all three conditions under one lock acquisition prevents Time-of-Check to Time-of-Use (TOCTOU) races across millisecond boundaries.

### Example 2: Thread-Safe Communication Between Coders and the Monitor

Coders and the monitor communicate through `sim->stop_flag` paired with per-dongle condition variables (`dongle->cond`) to prevent **lost wakeups** during shutdown:

1. **Coder waiting path (`take_one_dongle`):** A coder locks `dongle->mutex`, enqueues its request, and enters `while (!is_sim_stopped(sim) && !is_dongle_ready(...))`. Calling `pthread_cond_wait(&dongle->cond, &dongle->mutex)` atomically unlocks `dongle->mutex` and places the thread on the condition variable's sleep queue.
2. **Monitor shutdown path (`scan_coders` & `wake_all_dongles`):**
   * On burnout, `print_log(..., "burned out", 1)` sets `stop_flag = 1` under `log_mutex` $\rightarrow$ `stop_mutex` before printing the final line.
   * When all coders reach `number_of_compiles_required`, `scan_coders()` locks `log_mutex`, calls `set_sim_stopped(sim, 1)`, and unlocks `log_mutex`, ensuring no in-flight `print_log()` call prints after completion.
   * Immediately afterward, `wake_all_dongles()` iterates through every dongle, acquires `dongle->mutex`, and calls `pthread_cond_broadcast(&dongle->cond)`. Because `dongle->mutex` is acquired before broadcasting, any coder is either already asleep inside `pthread_cond_wait` (and receives the broadcast) or has not yet checked `is_sim_stopped()` (and sees `1` upon acquiring the lock), allowing all threads to exit cleanly for `pthread_join()`.

---

## Resources

* **Dijkstra, E. W. (1971).** *Hierarchical Ordering of Sequential Processes* — Foundational paper introducing the Dining Philosophers problem and resource hierarchy ordering.
* **Liu, C. L., & Layland, J. W. (1973).** *Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment* (*Journal of the ACM*, 20(1), 46–61) — Formal analysis of Earliest Deadline First (EDF) scheduling.
* **Arpaci-Dusseau, R. H., & Arpaci-Dusseau, A. C.** *Operating Systems: Three Easy Pieces* — Chapters on *Locks*, *Condition Variables*, and *Common Concurrency Problems*.
* **IEEE Std 1003.1 (POSIX.1-2017) Manual Pages** — `pthread_create(3)`, `pthread_mutex_lock(3)`, `pthread_cond_wait(3)`, `pthread_cond_timedwait(3)`, and `gettimeofday(2)`.

### AI Usage

AI tools were used during development as a technical review partner for specific tasks:

* **Concurrency Edge-Case Analysis:** Tracing potential lost-wakeup scenarios on `pthread_cond_wait` / `pthread_cond_timedwait` and comparing `FIFO` vs. `EDF` queue contention behavior across multi-coder test cases (`src/sim/dongle.c`, `src/sim/monitor.c`).
* **42 Norm Verification:** Reviewing function line counts (max 25 lines), file function counts (max 5 functions), and header structure across `src/sim/` and `src/heap/`.
* **Documentation Structuring:** Organizing the technical explanations in this `README.md` to match the required sections of the 42 subject. All C source files, data structures, and runtime tests were written, debugged, and validated by the author.