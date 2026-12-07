# Lab 17 — Threads Share Memory and Race (Linux)

## Goal

Observe how POSIX threads share a process address space and demonstrate a data
race by incrementing one shared counter without synchronization.

## Implementation

- `experiment.c` contains the shared worker and experiment runner.
- `fire_two.c` runs the first experiment with two threads.
- `fire.c` runs the expanded experiment with four threads.
- `experiment.h` declares the runner used by both programs.

Every thread executes one million `counter++` operations. The programs join
all successfully created threads before printing the counter and its expected
value.

## Build and run

On Linux with GCC, Make, and pthreads:

```sh
make
make test
```

`make test` runs both configurations. One recorded run printed:

```text
threads = 2, counter = 1201504 (expected 2000000)
threads = 4, counter = 1504288 (expected 4000000)
```

The exact results can differ from run to run. The experiment demonstrates lost
updates; it is not a correct way to maintain a shared counter.

## Observe

1. **Can threads modify the same variable?** Yes. Threads in one process share
   global and heap memory, so each worker can access `counter`.
2. **Why may the result be below the expected value?** `counter++` is a
   read-modify-write sequence, not one indivisible operation. Two threads can
   read the same old value and overwrite each other's updates.
3. **How can the race be prevented?** Guard the update with a
   `pthread_mutex_t`, or use an appropriate C atomic counter. The experiment
   intentionally leaves the update unprotected.

## Conclusion

Adding workers does not make an unsynchronized shared update reliable. A
mutex or atomic operation is required when the counter must reflect every
increment.
