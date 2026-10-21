# MATLAB

This folder contains MATLAB notes, lab exercises, exam-review programs, and
extra recitation-course solutions for ENGR 151. The files are learning examples
rather than a single application or installable package: open and run scripts
individually, and use the accompanying text files and PDFs where relevant.

This directory is organized by course topic so you can move from lecture notes,
to labs, to review problems in a straightforward order. Each script is meant to
be run from its own folder, with the nearby input/output files kept in the same
Current Folder as MATLAB expects.

## Quick start

1. Open the folder containing the script you want to run in MATLAB.
2. Set that folder as the Current Folder if needed.
3. Run the script by name (without the `.m` extension).
4. If the script reads or writes files, keep the data files in the same
   directory and review the output before rerunning it.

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
- [`class4.m`](class_notes/class4.m) provides additional practice with MATLAB
  basics, plotting, and general problem-solving examples.
- [`class5/class5.m`](class_notes/class5/class5.m) demonstrates text-file
  input/output, string processing, and randomizing records. It uses
  [`detail.txt`](class_notes/class5/detail.txt) as input and writes
  [`new.txt`](class_notes/class5/new.txt).
- [`class6.m`](class_notes/class6.m) has been updated with additional examples
  of user input, structures, plotting, and MATLAB workspace basics.

### Study playbooks

[`playbooks/`](playbooks/) contains quick chapter-by-chapter review notes for
key course topics:

- [`c1.md`](playbooks/c1.md) summarizes the introductory concepts and
  MATLAB basics covered in Chapter 1.
- [`c2.md`](playbooks/c2.md) reviews arrays, logic, `if`/`switch` flow
  control, and MATLAB command-line workflow.
- [`c3.md`](playbooks/c3.md) focuses on functions, recursion, and structured
  program design.
- [`c4.md`](playbooks/c4.md) covers plotting, data types, strings, and file
  handling.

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

- [`ex1.md`](exam1_review/ex1.md) introduces the first review set with
  foundational programming and MATLAB questions.
- [`ex2.m`](exam1_review/ex2.m) evaluates the Ackermann function recursively.
- [`ex3.m`](exam1_review/ex3.m) calculates a compound-growth sequence and
  writes it to `file.txt`.
- [`ex4-graph_generate.m`](exam1_review/ex4-graph_generate.m) generates points
  and animates a path through them.
- [`ex5-ant_animate.m`](exam1_review/ex5-ant_animate.m) animates ants moving and
  colliding along a line. It reads [`input_ex5.txt`](exam1_review/input_ex5.txt)
  and clears then periodically appends to
  [`output_ex5.txt`](exam1_review/output_ex5.txt).
- [`ex6.m`](exam1_review/ex6.m) checks a proposed matrix product by testing it
  against a random vector.

### Extra review-course problems

[`extra_RC/`](extra_RC/) contains two sets of recitation-course problems:

- [`extra_RC1/`](extra_RC/extra_RC1/) includes
  [`extra-rc-1.pdf`](extra_RC/extra_RC1/extra-rc-1.pdf), the supplied
  [`extra-rc-1-inputs.txt`](extra_RC/extra_RC1/extra-rc-1-inputs.txt), and
  three MATLAB solutions:
  [`problem1.m`](extra_RC/extra_RC1/problem1.m) processes number strings and
  nested vine data;
  [`problem2.m`](extra_RC/extra_RC1/problem2.m) fills a randomly punctured
  square matrix recursively; and
  [`problem3.m`](extra_RC/extra_RC1/problem3.m) calculates trapped water
  between stone heights.
- [`extra_RC2/`](extra_RC/extra_RC2/) includes
  [`extra-rc-2.pdf`](extra_RC/extra_RC2/extra-rc-2.pdf),
  [`extra-rc-2-inputs.txt`](extra_RC/extra_RC2/extra-rc-2-inputs.txt), and
  three MATLAB solutions:
  [`problem1-light_switch.m`](extra_RC/extra_RC2/problem1-light_switch.m)
  applies light-switch interval operations;
  [`problem2-contain_and_fill.m`](extra_RC/extra_RC2/problem2-contain_and_fill.m)
  searches terrain for matching patterns and the largest area that fits a
  concrete budget; and
  [`problem3-three-body_problem.m`](extra_RC/extra_RC2/problem3-three-body_problem.m)
  animates a three-body system.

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
- `exam1_review/ex5-ant_animate.m` reads `input_ex5.txt`, clears
  `output_ex5.txt` at startup, then periodically appends to it.
- `extra_RC/extra_RC1/problem1.m` and `problem3.m` read
  `extra-rc-1-inputs.txt`.
- The scripts in `extra_RC/extra_RC2/` read `extra-rc-2-inputs.txt`.
- `class_notes/class5/class5.m` reads `detail.txt` and replaces `new.txt`.
- `exam1_review/ex3.m` creates or replaces `file.txt`.

Scripts may prompt for input, rely on graphics, or overwrite generated files
in the Current Folder. Review the script and preserve any output you need
before running it again.