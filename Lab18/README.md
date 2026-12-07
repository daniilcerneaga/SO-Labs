# Lab 18

This folder contains the user-level thread implementation, the RISC-V context
switch routine, build integration, and report.

[Lab handout](<OS 2026 - Lab 18 - A User-Level Thread Switch (xv6).pdf>)
[LaTeX report source](report.tex) · [Markdown report](report.md)

- [`user/uthread.c`](user/uthread.c) implements a four-slot cooperative
  round-robin scheduler and three worker threads.
- [`user/uthread_switch.S`](user/uthread_switch.S) saves and restores the
  thread context.
- [`Makefile.inc`](Makefile.inc) registers and links `_uthread` when applied
  to a compatible xv6-riscv tree.

## Run in this repository

The working xv6 tree is in `Lab10/xv6`; its Makefile already registers the
program. Build and start it there:

```sh
cd Lab10/xv6
make DETFLAGS= qemu
```

At the xv6 shell, run `uthread`. The three workers should print in round-robin
order and finish with `uthread: all threads finished`.

For a separate xv6-riscv checkout, copy the two files from `user/` into its
`user/` directory, then include `Makefile.inc` before the `fs.img:` rule in
its Makefile.

See [report.md](report.md) for the design and Observe answers.

Compile the LaTeX report with `pdflatex report.tex` (run it twice for stable
cross-references).
