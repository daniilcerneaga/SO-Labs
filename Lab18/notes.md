# Observe

1. `uthread_switch` saves `ra`, `sp`, and `s0`–`s11` for the current thread,
   restores those registers for the next thread, then returns into its saved
   execution context.
2. A newly created thread begins at its worker function with a separate,
   16-byte-aligned stack. The initial `ra` and `sp` fields establish that
   starting context.
3. Scheduling is round-robin and cooperative. Workers give up the processor
   by calling `thread_yield`; a worker that does not yield cannot be
   interrupted by this user-level scheduler.
