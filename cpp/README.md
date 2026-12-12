# C++

This directory contains C++ notes and examples for ENGR 151: class notes on
formatted output, overloading, checked input and file streams, then classes,
inheritance, polymorphism, OpenGL figures, class templates, and the exam 3
review programs. Each source file is a small standalone lecture example rather
than part of a build system.

The C and C++ material is complementary. The [C guide](../C/README.md) covers
the C side of the course, the [MATLAB guide](../matlab/README.md) covers the
MATLAB side, and this directory contains the C++ implementations and the
C++-specific review programs.

## Quick start

Single-source programs are compiled and run in their own directory:

```sh
cd cpp/class_notes/class1
g++ date.cpp -o date
./date
```

Programs split between a header and several source files need every `.cpp`
listed, and no header:

```sh
cd cpp/class_notes/class2/circle
g++ circle_main.cpp circle_functions.cpp -o circle
./circle
```

Include a header with `#include` inside the sources. Do not pass `.h` files to
G++.

OpenGL programs link two extra libraries, placed **after** the source files:

```sh
g++ home.cpp figures.cpp main.cpp -o home -lglut -lGL
./home
```

Libraries must come after the sources on the command line. A reversed order
produces `undefined reference` errors even when the header is included
correctly.

## Contents

### Class notes

#### Class 1: formatted output, overloading, checked input, and file streams

[`class_notes/class1/`](class_notes/class1/) contains four small single-source
examples:

- [`date.cpp`](class_notes/class1/date.cpp) uses `<iomanip>`: `cout.fill('0')`
  and `setw` print a zero-padded date, then `setprecision(3)` shows that the
  same number prints with fewer significant digits.
- [`funcs_with_same_name.cpp`](class_notes/class1/funcs_with_same_name.cpp)
  declares three functions named `f` taking `int`, `double`, and
  `const char *`, then prints which one each call selects.
- [`input_with_check.cpp`](class_notes/class1/input_with_check.cpp) loops on
  `cin >> x`; when the extraction fails it calls `cin.clear()` and
  `cin.ignore(1000, '\n')` before prompting again, and stops at `-1`.
- [`file_input_and_output.cpp`](class_notes/class1/file_input_and_output.cpp)
  opens `5.txt` for reading and `2.txt` in append mode, checks both with
  `is_open()`, copies each line with `getline`, echoes it to `cout`, and closes
  both streams. If either open fails the message goes to `cerr`.

#### Class 2: classes, encapsulation, inheritance, and polymorphism

[`class_notes/class2/`](class_notes/class2/) is divided between a single
encapsulated class and a full class hierarchy.

The circle example in [`class2/circle/`](class_notes/class2/circle/):

- [`circle.h`](class_notes/class2/circle/circle.h) declares `Circle` with a
  default constructor, a radius constructor, a destructor, `move`, `zoom`, and
  `area`. The attributes `x`, `y`, and `r` are `private`.
- [`circle_functions.cpp`](class_notes/class2/circle/circle_functions.cpp)
  defines those members and keeps `PI` as a file-local `static const float`.
- [`circle_main.cpp`](class_notes/class2/circle/circle_main.cpp) constructs one
  default circle (radius 1) and one of radius 3.1, prints both areas, zooms the
  first by 4.5, and prints the new area again. The commented-out
  `cout << circ1.r` is the encapsulation boundary: the attribute is reachable
  from `main` only through the public methods.

The zoo example in [`class2/zoo/`](class_notes/class2/zoo/):

- [`animal.h`](class_notes/class2/zoo/animal.h) declares an abstract `Animal`
  with pure virtual `speak`, pure virtual `eat`, and a pure virtual destructor,
  then `Cow` (protected `grass`), `SickCow : Cow` (private `med`, added
  `TakeMed`), and `Monkey` (protected `banana`).
- [`animal_functions.cpp`](class_notes/class2/zoo/animal_functions.cpp) defines
  `Animal::~Animal`, `Cow::Cow/speak/eat`, `SickCow::SickCow/speak/TakeMed`, and
  `Monkey::Monkey/speak/eat`. A pure virtual destructor still needs this
  out-of-line definition.
- [`people.h`](class_notes/class2/zoo/people.h) declares `Employee` with a
  public `get_name` and a protected `set_name` plus `name`, then
  `Tamer : Employee` with `Feed(Animal *)`, `Boss : Employee` with
  `hire_tamer` and `command`, and a `Zoo` holding `Animal **a`, one `Tamer`, and
  one `Boss`.
- [`people_functions.cpp`](class_notes/class2/zoo/people_functions.cpp) defines
  the `Employee`, `Tamer`, and `Boss` members, including `Boss::hire_tamer`,
  which returns a `Tamer` by value.
- [`zoo_functions.cpp`](class_notes/class2/zoo/zoo_functions.cpp) fills `a`
  through `switch (i % 4)` with a `Cow`, a `SickCow`, a `Monkey`, and a
  `Monkey(1)`, and the destructor deletes each element before the array.
- [`zoo_main.cpp`](class_notes/class2/zoo/zoo_main.cpp) constructs
  `Zoo z(10, "Bob")`, hires a tamer, has the boss command that tamer, then
  feeds all ten animals through `Tamer::Feed`.
- [`hierarchy.md`](class_notes/class2/zoo/hierarchy.md) holds the two `graph TB`
  diagrams for the animal and the people hierarchies.

Compile the zoo example with all four sources:

```sh
cd cpp/class_notes/class2/zoo
g++ zoo_main.cpp zoo_functions.cpp people_functions.cpp animal_functions.cpp -o zoo
./zoo
```

Leaving out `animal_functions.cpp` loses the definition of
`Animal::~Animal()` and the derived methods, and the link fails.

#### Class 3: OpenGL figures and class templates

The house example in [`class_notes/class3/home/`](class_notes/class3/home/)
splits shapes from the assembled figure:

- [`figures.h`](class_notes/class3/home/figures.h) declares `Point`, an abstract
  `Shape` with pure virtual `draw` and a pure virtual destructor, and
  `Rectangle` / `Triangle` storing their corners plus a colour.
- [`figures.cpp`](class_notes/class3/home/figures.cpp) gives `Shape::~Shape` an
  empty body and implements both `draw` methods: each sets the colour with
  `glColor3f`, then issues `GL_QUADS` for the rectangle and
  `GL_TRIANGLE_STRIP` for the triangle.
- [`home.h`](class_notes/class3/home/home.h) declares `Home` with a `Point`, the
  three sizes `w`, `h`, `o`, and `Shape *sh[5]`.
- [`home.cpp`](class_notes/class3/home/home.cpp) seeds `srand` with `time`, then
  allocates the body, the door, two windows, and the roof triangle, colouring
  each with `paint`'s random `rand() / RAND_MAX` values. The destructor deletes
  all five, `draw` forwards to all five, and `zoom` selects `zoomin` or
  `zoomout` by doubling `w`, `h`, `o` by 1.01 or halving them by 1.01.
- [`main.cpp`](class_notes/class3/home/main.cpp) is the GLUT entry point.
  `glDraw` constructs a `Home` from `static` `width`, `height`, and `owidth`,
  calls `zoom`, then clears, draws, and swaps buffers. `TimeStep` requeues
  itself with `glutTimerFunc` and calls `glutPostRedisplay`.
- [`MakeFile`](class_notes/class3/home/MakeFile) builds `home` from
  `main.cpp`, `home.cpp`, and `figures.cpp`, with `-lglut -lGL` as `LIBS`.

[`class_notes/class3/template/complex.cpp`](class_notes/class3/template/complex.cpp)
is the only template example: `template <class TYPE> class Complex` inside an
anonymous namespace, with a default constructor and a two-argument constructor,
both storing `R` and `I`. `main` instantiates `Complex<double>` and
`Complex<int>`, assigns a temporary to the second, and uses
`typedef Complex<char> CComplex` for a `Complex<char>`.

### Exam 3 review

[`exam3/`](exam3/) contains the three review programs plus their class sketch:

- [`README.md`](exam3/README.md) sketches the classes for each exercise with
  Mermaid. `+` marks a method and `-` marks an attribute.
- [`ex2.cpp`](exam3/ex2.cpp) is the moving OpenGL bus: an abstract `Shape`, a
  concrete `Rectangle`, a `Square` that reuses `Rectangle` with one side value,
  a `Circle` built from `GL_TRIANGLE_FAN`, and a `Bus` holding six `Square`
  windows, one `Square` front window, one `Rectangle` body, and two `Circle`
  wheels. `Bus::draw` sets the colour, then draws body, windows, and wheels in
  that order.
- [`ex3.cpp`](exam3/ex3.cpp) models boarding with a `std::stack`. `Ticket` keeps
  an `id` and a luggage `size` and prints `number: n, luggage: s`;
  `Passenger` holds one `Ticket`; `Bus` holds `seats`, `capacity`, and
  `std::stack<Passenger> passengers`. `board` decreases `capacity` and pushes on
  success, reporting ACCEPTED or REFUSED with a reason, `bus_go` prints the
  journey, and `drop` pops from the top so the last aboard leaves first.
- [`ex5.cpp`](exam3/ex5.cpp) is the Gerberan war. `Creature` stores `stamina` and
  `id`, halves `stamina` in `attack` rounding up, and exposes a virtual
  `injured`. `Gerb` keeps the base behaviour; `Human` overrides `injured` so a
  roll below the dodge probability returns without damage. `Fight::round` holds
  one `Human` and one `Gerb` by value and prints each attack; `main` builds two
  `std::queue`s from `get_input`, then pops the loser after each round.
- [`command`](exam3/command) records one strict `g++` line for `ex5.cpp`.

Compile the review programs individually:

```sh
cd cpp/exam3
g++ -std=c++17 ex3.cpp -o ex3
./ex3
```

`ex2.cpp` is the only one of the three that needs the graphics libraries:

```sh
g++ -std=c++17 ex2.cpp -o ex2 -lglut -lGL
./ex2
```

## Building a program

For a basic standalone program:

```sh
g++ program.cpp -o program
./program
```

For a program split across several translation units:

```sh
g++ main.cpp functions.cpp another.cpp -o program
./program
```

A header with its source is included, never compiled on its own. The three
graphics programs are `class_notes/class3/home/main.cpp`,
`exam3/ex2.cpp`, and any future exercise that calls `gl*`.

The course-style strict build is:

```sh
g++ source.cpp -o result \
  -O2 -Werror -Wall -Wextra -Wconversion -Wsign-conversion -Wvla -Wpedantic \
  -Wno-unused-result -std=c++17
```

Add `-lglut -lGL` at the end when the program uses OpenGL.

AddressSanitizer is useful for learning about container and pointer errors:

```sh
g++ source.cpp -o result -std=c++17 -fsanitize=address -g
./result
```

Run programs from the directory containing their input files. Relative names
such as `5.txt` refer to the process's current working directory, not the
source directory.

## Working with files

Most C++ examples here only use the standard streams. The one exception is
`class_notes/class1/file_input_and_output.cpp`:

- It reads `5.txt`.
- It appends to `2.txt`.
- Neither file is tracked, so create `5.txt` in that directory before running
  the program.
- `ofstream` in append mode leaves the existing contents of `2.txt` untouched,
  so repeated runs keep adding lines.

`exam3/ex3.cpp` and `exam3/ex5.cpp` print to standard output only; no file is
needed.

## Common pitfalls

- List every needed `.cpp` on the command line. The `circle`, `zoo`, and
  `home` examples each span two or more sources.
- Never compile a `.h` file directly. `figures.h`, `home.h`, `circle.h`,
  `animal.h`, and `people.h` are included, not compiled.
- A class declared with `virtual ... = 0` still needs a definition when the
  destructor is the pure virtual member, which is why `Shape` and `Animal` both
  define their destructor in a source file.
- Pass the OpenGL libraries last, and only for the programs that use them.
- `class_notes/class3/home/MakeFile` declares `$(MAIN)` with no prerequisites,
  so an existing `home` binary makes `make` report that there is nothing to do.
  Delete the binary or run `make clean` after editing a source.
- `Home` is constructed inside `glDraw` on every frame, so the sizes that
  `zoom` updates live in `static` locals of `glDraw`, not in `Home`. A
  persistent figure has to be hoisted out of the callback.
- `Fight` stores its two combatants by value. `set_human` and `set_gerb` copy
  the survivor's remaining stamina, and they must be called only after the
  corresponding queue has been popped, never on an empty queue.
- A class that owns a pointer array (`Zoo::a`, `Home::sh`) must delete every
  element before the array itself, and both examples do this in the
  destructor.
