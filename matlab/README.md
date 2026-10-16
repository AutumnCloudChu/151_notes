# MATLAB

This folder contains MATLAB notes, lab exercises, exam-review programs, and
extra recitation-course solutions for ENGR 151. The files are learning examples
rather than a single application or installable package: open and run scripts
individually, and use the accompanying text files and PDFs where relevant.

## Contents

### Class notes

[`class_notes/`](class_notes/) contains scripts for classes 1–6:

- [`class1.m`](class_notes/class1.m) introduces MATLAB commands, scalar
  calculations, vectors and matrices, indexing, and array versus matrix
  operations.
- [`class2.m`](class_notes/class2.m) demonstrates comparison and logical
  operators, conditionals, `switch`, loops, and logical indexing.
- [`class3.m`](class_notes/class3.m) gives examples of user-defined functions
  and recursion.
- [`class5/class5.m`](class_notes/class5/class5.m) demonstrates text-file
  input/output, string processing, and randomizing records. It uses
  [`detail.txt`](class_notes/class5/detail.txt) as input and writes
  [`new.txt`](class_notes/class5/new.txt).
- [`class6.m`](class_notes/class6.m) includes a small input function and
  examples using structures.

### Labs

[`labs/`](labs/) contains the lab exercises and their supporting material:

- [`l2/ODD_GENERATE_SQUARES.m`](labs/l2/ODD_GENERATE_SQUARES.m) prompts for an
  odd size and constructs a magic square.
- [`l3/dfs.m`](labs/l3/dfs.m) reads a character map and searches from its
  start position, counting reachable targets. Its map is
  [`l3/map.txt`](labs/l3/map.txt); the lab handout is
  [`l3/l3.pdf`](labs/l3/l3.pdf).

### Exam 1 review

[`exam1_review/`](exam1_review/) includes [`exam1_review.pdf`](exam1_review/exam1_review.pdf)
and several practice programs:

- [`ex2.m`](exam1_review/ex2.m) evaluates the Ackermann function recursively.
- [`ex3.m`](exam1_review/ex3.m) calculates a compound-growth sequence and
  writes it to `file.txt`.
- [`ex6.m`](exam1_review/ex6.m) checks a proposed matrix product by testing it
  against a random vector.
- [`ant_animate.m`](exam1_review/ant_animate.m) animates ants moving and
  colliding along a line. It reads [`input_ex5.txt`](exam1_review/input_ex5.txt)
  and clears then periodically appends to
  [`output_ex5.txt`](exam1_review/output_ex5.txt).
- [`graph_generate.m`](exam1_review/graph_generate.m) generates points and
  animates a path through them.

### Extra review-course problems

[`extra_RC/`](extra_RC/) is divided into two problem sets:

- [`extra_RC1/`](extra_RC/extra_RC1/) contains
  [`extra-rc-1.pdf`](extra_RC/extra_RC1/extra-rc-1.pdf) and MATLAB files for
  string/numeric exercises. [`water.m`](extra_RC/extra_RC1/water.m) prompts
  for stone heights and calculates trapped water; [`vines.m`](extra_RC/extra_RC1/vines.m)
  processes a string representation of vines.
- [`extra_RC2/`](extra_RC/extra_RC2/) contains
  [`extra-rc-2.pdf`](extra_RC/extra_RC2/extra-rc-2.pdf), the supplied
  [`extra-rc-2-inputs.txt`](extra_RC/extra_RC2/extra-rc-2-inputs.txt), and
  scripts including `light_switch.m` (light-switch interval operations) and
  `three-body_problem.m` (a three-body animation). `problem2.m` is also
  included.

## Running the scripts

1. Open the directory containing the script in MATLAB, or set MATLAB's Current
   Folder to that directory.
2. Run the script by entering its filename without the `.m` extension. For
   example, from `labs/l3`, enter `dfs`.
3. Follow any prompts in the Command Window. Scripts that create plots or
   animations open MATLAB figures.

Many scripts use filenames relative to MATLAB's Current Folder, so run them
from the same directory as their related data files. In particular:

- `labs/l3/dfs.m` reads `map.txt`.
- `exam1_review/ant_animate.m` reads `input_ex5.txt`, clears `output_ex5.txt`
  at startup, then periodically appends to it.
- `extra_RC/extra_RC2/light_switch.m` and
  `three-body_problem.m` read `extra-rc-2-inputs.txt`.
- `class_notes/class5/class5.m` reads `detail.txt` and replaces `new.txt`.
- `exam1_review/ex3.m` creates or replaces `file.txt`.

Scripts may prompt for input, rely on graphics, or overwrite generated files
in the Current Folder. Review the script and preserve any output you need
before running it again.