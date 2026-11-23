# 151 Notes

Notes, examples, and practice materials for ENGR 151. This repository contains
C, C++, and MATLAB class notes, lab exercises, exam review, and extra
recitation-course problems.

## Repository contents

- [`matlab/`](matlab/) contains MATLAB scripts and exercises, along with
  supporting input files and PDF handouts.
- [`matlab/README.md`](matlab/README.md) describes the available materials
  and gives instructions for running the scripts.
- [`C/`](C/) contains C programming examples and class notes. The initial
  programs are in [`C/class_notes/class1/`](C/class_notes/class1/)
- [`C/README.md`](C/README.md) documents the C examples, build commands,
  recitation exercises, and study playbooks.
- [`cpp/`](cpp/) contains C++ class examples for overloading functions,
  formatted output, and checked input.

## C and C++ examples

The C examples can be compiled with GCC or another C11-compatible compiler.
Run standalone programs from the directory containing their source and input
files:

```sh
cd C/class_notes/class1
gcc goodmorning.c -o goodmorning
./goodmorning
```

The C++ examples can be compiled with G++:

```sh
cd cpp/class_notes/class1
g++ date.cpp -o date
./date
```

## Getting started

No repository-wide build or package setup is required. Choose the language and
topic folder you need:

- Follow the [C guide](C/README.md) for C build instructions and a detailed
  index of examples.
- Follow the [MATLAB guide](matlab/README.md) for MATLAB class notes, labs,
  review scripts, and relative-file usage.
- Open a C++ source file under [`cpp/`](cpp/) directly and compile it with
  G++; the examples are small standalone programs.

Some examples prompt for input, read local data files, create output files,
or display plots or graphics. Run MATLAB scripts from their containing folder,
and run C or C++ programs from the folder containing any required input data.
