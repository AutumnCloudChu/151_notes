# C

This directory contains C notes and examples for ENGR 151. It includes short
lecture examples, structured review playbooks, and larger exam and
recitation-course exercises. The programs demonstrate C fundamentals, arrays,
pointers, dynamic memory, file I/O, and common algorithms.

The C and MATLAB material is complementary: the
[MATLAB guide](../matlab/README.md) covers the MATLAB side of the course,
while this directory contains the C implementations and C-specific review
notes.

## Quick start

This repository does not contain a project-wide build system. Compile each C
source file separately, or compile the source files needed by a multi-file
program.

Use GCC as the standard compiler:

```sh
cd C/class_notes/class1
gcc goodmorning.c -o goodmorning
./goodmorning
```

For a shared header and implementation, compile all required `.c` files:

```sh
cd C/class_notes/class1
gcc ans_main.c ans.c -o ans_main
./ans_main
```

Do not pass `.h` header files to GCC. Include headers with `#include` in the
source files instead.

The course-style warning set used by several examples is:

```sh
gcc source.c -o result \
  -O2 -Werror -Wall -Wextra -Wconversion -Wvla -Wpedantic \
  -Wstrict-prototypes -Wno-unused-result -std=c11 -lm
```

AddressSanitizer can also be useful for learning about memory errors:

```sh
gcc source.c -o result -std=c11 -fsanitize=address -g
./result
```

Run programs from the directory containing their input files. Relative names
such as `grades.txt` and `input.bf` refer to the process's current working
directory.

## Contents

### Class notes

[`class_notes/`](class_notes/) is divided into the lecture topics covered in
three class groups.

#### Class 1: compilation, preprocessing, and functions

[`class_notes/class1/`](class_notes/class1/) introduces basic C syntax,
preprocessing, scope, headers, and separate compilation:

- [`goodmorning.c`](class_notes/class1/goodmorning.c) demonstrates macros,
  `#ifdef`, `#ifndef`, and functions.
- [`blocks.c`](class_notes/class1/blocks.c) demonstrates block scope,
  variable initialization, basic types, and increment/decrement operators.
- [`ans.h`](class_notes/class1/ans.h) declares `answer()`.
- [`ans.c`](class_notes/class1/ans.c) defines `answer()`.
- [`ans_main.c`](class_notes/class1/ans_main.c) reads a double, calls
  `answer()`, and prints the result. Compile it with `ans.c`.

Example:

```sh
gcc ans_main.c ans.c -o ans_main
./ans_main
```

#### Class 2: types, control flow, and structures

[`class_notes/class2/`](class_notes/class2/) covers C types, loops, conditions,
`goto`, `switch`, random numbers, and structures:

- [`types.c`](class_notes/class2/types.c) compares integer and floating-point
  division and describes common C types.
- [`types3.c`](class_notes/class2/types3.c) demonstrates explicit type casts.
- [`notes_about_loops_and_ifelse.c`](class_notes/class2/notes_about_loops_and_ifelse.c)
  compares `if`/`else`, `while`, `do-while`, `for`, `break`, and `continue`.
- [`jump.c`](class_notes/class2/jump.c) demonstrates `goto` and why structured
  control flow is preferred.
- [`switch.c`](class_notes/class2/switch.c) uses `switch` and `rand()` to select
  a random card rank.
- [`nearest.c`](class_notes/class2/nearest.c) reads two floats and applies an
  example rounding calculation.
- [`struct.c`](class_notes/class2/struct.c) defines a `person` structure and
  passes it to a function.

#### Class 3: arrays and pointers

[`class_notes/class3/`](class_notes/class3/) is divided between arrays and
pointers.

Array examples in
[`class_notes/class3/arrays/`](class_notes/class3/arrays/):

- [`arr_and_f.c`](class_notes/class3/arrays/arr_and_f.c) passes an array to a
  function and calculates an average.
- [`die.c`](class_notes/class3/arrays/die.c) simulates one die.
- [`dice.c`](class_notes/class3/arrays/dice.c) simulates four dice with
  ten sides and counts their sums.
- [`dice_m.c`](class_notes/class3/arrays/dice_m.c) uses a two-dimensional
  table for a larger dice simulation.

Pointer and dynamic-memory examples in
[`class_notes/class3/pointers/`](class_notes/class3/pointers/):

- [`pointer.c`](class_notes/class3/pointers/pointer.c) demonstrates pointers,
  double pointers, dereferencing, and addresses.
- [`string_pointer.c`](class_notes/class3/pointers/string_pointer.c) shows
  array and pointer notation for character strings.
- [`swap.c`](class_notes/class3/pointers/swap.c) swaps two integers by
  passing their addresses.
- [`struct_pointer.c`](class_notes/class3/pointers/struct_pointer.c) combines
  structures, pointers, heap allocation, and `free`.

### Exam 2 review

[`exam2/`](exam2/) contains longer C review programs:

- [`ex2.c`](exam2/ex2.c) reads student grades, calculates averages, writes a
  grade file, and uses structures and dynamically allocated arrays.
- [`ex3.c`](exam2/ex3.c) implements a three-category guessing game using
  structures, random selection, input validation, and dynamic storage.
- [`ex4.c`](exam2/ex4.c) implements a recursive Tower of Hanoi solution and
  writes each move to `output.txt`.
- [`ex5.c`](exam2/ex5.c) implements a small command interpreter for a
  Brainfuck-style input stored in [`input.bf`](exam2/input.bf).

Run these programs from [`exam2/`](exam2/) so relative input and output paths
resolve correctly:

```sh
cd C/exam2
gcc ex2.c -o ex2
./ex2
```

`ex2.c` reads [`grades.txt`](exam2/grades.txt) and writes `final_grades.txt`.
`ex5.c` reads [`input.bf`](exam2/input.bf).

The [`command`](exam2/command) file contains an example GCC command for
compiling `ex5.c` with strict warnings and AddressSanitizer.

### Recitation-course exercises

[`extra-rcs/`](extra-rcs/) contains solutions and supporting inputs for larger
recitation problems.

#### Extra RC 3

[`extra-rcs/extra-rc3/`](extra-rcs/extra-rc3/) contains grid and sliding-tile
examples:

- [`task1_part1.c`](extra-rcs/extra-rc3/task1_part1.c) counts markers around
  blocked cells and writes [`new_map.txt`](extra-rcs/extra-rc3/new_map.txt).
- [`task1_part2.c`](extra-rcs/extra-rc3/task1_part2.c) calculates toroidal
  distances to blocked cells.
- [`task2_part1.c`](extra-rcs/extra-rc3/task2_part1.c) applies left, right,
  up, and down combine operations to a 2048-style board.
- [`task2_part2.c`](extra-rcs/extra-rc3/task2_part2.c) adds random tiles and
  provides a playable 2048-style loop.

Supporting files include [`extra-rc-3-sss.txt`](extra-rcs/extra-rc3/extra-rc-3-sss.txt),
[`extra-rc-3-ccc-in.txt`](extra-rcs/extra-rc3/extra-rc-3-ccc-in.txt), and
[`extra-rc-3-ccc-out.txt`](extra-rcs/extra-rc3/extra-rc-3-ccc-out.txt).
The example [`command`](extra-rcs/extra-rc3/command) compiles
`task1_part2.c` with strict warnings and AddressSanitizer.

#### Extra RC 4

[`extra-rcs/extra-rc4/`](extra-rcs/extra-rc4/) contains a constraint-solving
design exercise:

- [`part1.c`](extra-rcs/extra-rc4/part1.c) reads a design specification,
  clones candidate designs, checks legal placements, and searches for a
  solution.

The directory includes specifications for the digital notepad, electronic
calculator, and hyperaccurate laser pointer examples:

- [`extra-rc-4-digital-notepad.txt`](extra-rcs/extra-rc4/extra-rc-4-digital-notepad.txt)
- [`extra-rc-4-electronic-calculator.txt`](extra-rcs/extra-rc4/extra-rc-4-electronic-calculator.txt)
- [`extra-rc-4-hyperaccurate-laser-pointer.txt`](extra-rcs/extra-rc4/extra-rc-4-hyperaccurate-laser-pointer.txt)

Run the program from this directory and edit the input filename or program
selection as required by the exercise:

```sh
cd C/extra-rcs/extra-rc4
gcc part1.c -o part1 -std=c11 -Wall -Wextra -fsanitize=address
./part1
```

The [`command`](extra-rcs/extra-rc4/command) file contains the original strict
GCC build settings.

### Study playbooks

[`playbooks/`](playbooks/) contains chapter-by-chapter C review notes:

- [`c5.md`](playbooks/c5.md) covers functions, headers, macros, preprocessing,
  compilation, separate files, and libraries.
- [`c6.md`](playbooks/c6.md) covers coding conventions, numeric types,
  structures, `goto`, `switch`, random numbers, and loops.
- [`c7.md`](playbooks/c7.md) covers arrays, pointers, dynamic memory, and
  pointer/structure interactions.
- [`c8.md`](playbooks/c8.md) covers flowcharts, file I/O, string comparison,
  algorithms, linear search, binary search, and complexity.

## Building a program

For a basic standalone program:

```sh
gcc program.c -o program
./program
```

For a program that uses `math.h`:

```sh
gcc program.c -o program -lm
```

For a program split across several source files:

```sh
gcc main.c functions.c another.c -o program
./program
```

For a course-style strict build:

```sh
gcc main.c -o program -O2 -Werror -Wall -Wextra \
  -Wconversion -Wvla -Wpedantic -Wstrict-prototypes \
  -Wno-unused-result -std=c11
```

VS Code tasks are available in a few class folders. Open the `.c` file and use
the default C/C++ build task to compile the active file.

## Working with files

C programs in this folder open files using relative paths:

- `exam2/ex2.c` reads `grades.txt` and writes `final_grades.txt`.
- `exam2/ex5.c` reads `input.bf`.
- `extra-rcs/extra-rc3/task1_part1.c` reads `extra-rc-3-sss.txt`.
- `extra-rcs/extra-rc3/task1_part2.c` reads `extra-rc-3-sss.txt`.
- `extra-rcs/extra-rc3/task2_part1.c` reads `extra-rc-3-ccc-in.txt`.
- `extra-rcs/extra-rc4/part1.c` reads an exercise-specific text file.

Always `cd` into the program directory before running it, or make sure the
program is given or its relative paths point to the correct files. Preserve
generated output files before rerunning a program that overwrites them.

## C and MATLAB comparison

The course also contains MATLAB examples in the [`matlab/`](../matlab/)
directory. The [MATLAB README](../matlab/README.md) explains that material and
how to run MATLAB scripts.

The two languages have useful conceptual parallels:

- C functions require declared return types and parameter types; MATLAB
  functions commonly use dynamic types and separate files with matching names.
- C arrays are fixed-size, contiguous memory objects in many use cases; MATLAB
  arrays are more dynamic and provide built-in matrix operations.
- C structures require a fixed field layout; MATLAB structures are more
  dynamic.
- C heap allocation requires `malloc` or `calloc` followed by `free`; MATLAB
  manages memory automatically.
- C passes large arrays as pointers to the caller's first element, while
  MATLAB passes array values through copy-on-write semantics.
- C uses `printf`, `fscanf`, `fprintf`, and `fopen` for console and file I/O;
  MATLAB uses functions such as `fprintf`, `fileread`, and `fopen`.
- C uses `0` for false and a nonzero value for true; MATLAB uses logical values
  and treats nonzero values as true in many contexts.

## Common pitfalls

- Initialize every pointer, especially before dereferencing it.
- Check `malloc` and `calloc` return values for `NULL`.
- Pair every heap allocation with exactly one `free`.
- Set freed pointers to `NULL` when they could be used again.
- Do not dereference `NULL` or use memory after it is freed.
- Do not return a pointer to a local stack variable.
- Do not write past the end of an array.
- Use `%d` for `int`, `%f` for `float`, `%lf` for `double`, and `%p` for
  pointers cast to `void *`.
- Pass the array length separately with an array parameter.
- Use a full data-type cast when a conversion could lose precision.
- Never use `goto` or global variables in submitted ENGR 151 C work unless an
  exercise explicitly requires it.
- Review generated output before rerunning a program that overwrites or
  appends to files.