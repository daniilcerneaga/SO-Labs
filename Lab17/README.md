# Lab 17

This folder contains the Linux/pthreads source code and report for the shared
memory race experiment.

[Lab handout](<OS 2026 - Lab 17 - Threads Share Memory and Race (Linux).pdf>)
[LaTeX report source](report.tex) · [Markdown report](report.md)

```sh
make
make test
```

`fire_two` is the two-thread version; `fire` is the four-thread version.
Both intentionally omit synchronization so the lost-update race can be
observed. See [report.md](report.md) for the analysis and Observe answers.

Compile the LaTeX report with `pdflatex report.tex` (run it twice for stable
cross-references).
