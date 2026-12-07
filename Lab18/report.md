# Lab 18 — A User-Level Thread Switch (xv6)

## Goal

Implement cooperative user-level threads in xv6 by saving one thread's CPU
context and restoring another's, without adding kernel thread system calls.

## Files and design

- `user/uthread.c` manages four thread slots: the main thread and three
  workers. The scheduler selects runnable threads in round-robin order.
- `user/uthread_switch.S` saves and restores `ra`, `sp`, and `s0`–`s11`.
- `Makefile.inc` registers the program and links the assembly switch routine.

Each thread has its own 4096-byte, 16-byte-aligned stack. A new thread starts
with its saved return address set to the worker function and its stack pointer
set to the aligned stack top. A worker yields after each printed number and
marks its slot free when complete.

The context layout is 14 consecutive 64-bit registers:

| Register | Byte offset |
| --- | ---: |
| `ra` | 0 |
| `sp` | 8 |
| `s0`–`s11` | 16–104, in 8-byte steps |

The assembly offsets match the field order in `struct context`.

## Build and run

In this repository, the modified xv6 tree is `Lab10/xv6`:

```sh
cd Lab10/xv6
make DETFLAGS= qemu
```

At the xv6 prompt:

```text
uthread
```

The program was tested in QEMU. The three workers alternated in A/B/C order
for values 0 through 4, then printed:

```text
uthread: all threads finished
```

## Observe

1. The assembly routine saves the current thread's return address, stack
   pointer, and callee-saved registers, then restores those values from the
   next thread's context. Returning from the assembly routine resumes that
   thread on its own stack.
2. A new thread's context needs an initial `ra` pointing to its function and
   an aligned `sp` at the top of its private stack. The function's prologue
   establishes any callee-saved register values it needs.
3. The scheduler is cooperative: a running thread remains on the CPU until it
   explicitly yields or exits. The round-robin scan then selects the next
   runnable slot.

## Conclusion

The experiment demonstrates that context switching can be performed in
user space when threads yield cooperatively. It does not provide preemption:
a worker that never yields would prevent the other user-level threads from
running.
