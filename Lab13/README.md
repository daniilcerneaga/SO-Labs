# Lab 13 — Semaphores in Your Own Kernel (xv6)

This folder contains the original lab handout, the LaTeX report source, and
the required Observe answers.

- [`OS 2026 - Lab 13 - Semaphores in Your Own Kernel (xv6).pdf`](<OS 2026 - Lab 13 - Semaphores in Your Own Kernel (xv6).pdf>) is the assignment.
- [`report.tex`](report.tex) is the report source.
- [`notes.txt`](notes.txt) contains concise answers to the Observe questions.
- The semaphore implementation and runnable tests are in
  [`Lab10/xv6`](../Lab10/xv6): `kernel/sem.c`, `user/semtest.c`, and
  `user/mix.c`. The xv6 Makefile and syscall interface are updated there.

To build the xv6 image and run the test programs:

```sh
cd Lab10/xv6
make DETFLAGS= fs.img
make DETFLAGS= qemu
```

At the xv6 prompt, run `semtest`, `mix`, and `mix lock`. The report describes
the expected observations and implementation details.

To compile the report with a LaTeX installation:

```sh
pdflatex report.tex
pdflatex report.tex
```
