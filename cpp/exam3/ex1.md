# Ex. 1 — Basic C++ questions

## **1**

**What is the link between C and C++?**

- C++ keeps the syntax, the types, and the compilation model of C, and is described as almost a superset of it: most valid C is valid C++.
- What C++ adds is what C cannot express: classes, templates, exceptions, references, `new` and `delete`, namespaces, and the standard library.
- The link is also practical: the same toolchain compiles both, a C header can be used from C++ through `<cxxx>`, and both produce native code.
- "Almost" because some C is rejected in C++: implicit `int`, narrowing inside `{}`, a string literal assigned to `char*`, and `void*` converted to `T*` without a cast.

## **2**

**What is a namespace?**

- A named scope for declarations. `std::cout` is the name `cout` inside namespace `std`.
- Its purpose is to prevent collisions: two libraries can both define `Print` as long as they put it in different namespaces.
- `using namespace std;` makes every name of `std` visible in the current scope, which is why the class 1 examples write `cout` directly.
- An unnamed namespace gives internal linkage, which is why helper functions in the exam programs are wrapped in `namespace { ... }`.

## **3**

**How to use the input/output in C++?**

- Include `<iostream>`, then use the objects `std::cin`, `std::cout`, and `std::cerr`. There are no format specifiers: the type decides the conversion.
- `>>` extracts and `<<` inserts, and both return the stream, so calls can be chained: `cout << "number: " << id << ", luggage: " << size;`.
- A string with spaces needs `getline(cin, s)`; `cin >> s` stops at the first whitespace.
- `'\n'` and `std::endl` both end the line, but `endl` also flushes the buffer, so use `'\n'` inside a loop.

The checked read from class 1:

```cpp
if (!(cin >> x)) {
  cin.clear();
  cin.ignore(1000, '\n');
  cout << "Wrong input, try again.\n";
}
```

## **4**

**What are operator and function overloading?**

- Function overloading: several functions with one name, distinguished by the parameter list. The compiler prefers an exact match over a conversion.
- Operator overloading: the same mechanism applied to an operator, so `a + b` is a function call when an operand is a class type.
- Both are resolved at compile time. Nothing is decided at run time and no selection code is generated.

```cpp
double f(double a);
int f(int a);
const char *f(const char *a);
```

- Three declarations, one name. `f(2)` selects the `int` version without the caller writing a type.
- Constructors can be overloaded too: `Circle()` and `Circle(float radius)` in `circle.h`.

## **5**

**What is the difference between `delete` and `delete[]`?**

- `delete` releases one object created by `new`; `delete[]` releases an array created by `new T[n]`.
- `new T[n]` stores the element count. `delete[]` reads it, calls the destructor on every element, then deallocates with the array form.
- Using the wrong form is undefined behavior. With one object it may appear to work; with a class that has a destructor, only `delete[]` destroys every element and only then is the memory released correctly.
- The rule is a pairing: `new` with `delete`, `new[]` with `delete[]`, `malloc` with `free`. Mixing them is never correct.

## **6**

**How to concatenate strings in C++?**

- With `std::string`: `s + t` returns a new string, `s += t` appends in place, `s.append(t)` is the named form.
- A number must be converted first: `to_string(n)`, or build the whole line with `std::ostringstream`.
- `+` is an operator of `std::string`, so at least one operand must be a class type. Two C string literals do not concatenate: `"a" + "b"` adds two pointers.
- Printing several pieces is not concatenation. `cout << "number: " << id` writes three things to a stream and builds no string.

```cpp
std::string s = "number: ";
s += std::to_string(id);
s += ", luggage: ";
s += std::to_string(size);
```

## **7**

**What does a vector bring, compared to an array?**

- A size decided at run time and adjusted automatically, so the count does not have to be known when the code is written.
- The size travels with the object: `v.size()` instead of a separate length parameter, and `v.at(i)` for a checked access.
- Operations that an array cannot have: `push_back`, `pop_back`, `erase`, `swap`, and assignment of one whole container to another.
- It frees its storage in its destructor, so no manual `delete[]` and no leak on an early return.
- The fixed-size case still has a container: `std::array<int, 6>`, used in `exam3/ex2.cpp` for the six windows. A raw array is only needed when the size is a compile-time constant and no container features are wanted.

```cpp
vector<int> v1(4, 100);   // four elements, each initialized to 100
vector<int> v2;
v2.push_back(2);
v2.swap(v1);
```

## **8**

**How to use file input/output in C++?**

- Include `<fstream>` and declare `std::ifstream` for input and `std::ofstream` for output. The constructor takes the file name and opens it.
- Always test the open before reading: `is_open()`. A failed open is silent otherwise.
- Read a line with `getline(stream, s)`; write with `<<`, exactly as with `cout`.
- The open mode is the second constructor argument: `ios::app` appends, the default truncates.
- Close explicitly when the file must be complete before the program continues.

```cpp
ifstream a("5.txt");
ofstream b("2.txt", ios::app);
if (a.is_open() && b.is_open()) {
  while (getline(a, s)) {
    b << s << endl;
  }
  b.close();
  a.close();
}
```

## **9**

**What is an inline function?**

- A function whose definition may appear in a header included by several translation units, without breaking the one-definition rule.
- Without `inline`, a function defined in a header included twice gives the linker a multiple definition.
- It is also a hint that the call may be expanded at the call site, but the compiler is free to ignore the hint.
- Any function defined inside a class body is implicitly inline, which is why `get_size()`, `get_id()`, and `Print()` in `exam3/ex3.cpp` can be written in the class and compiled in several files.
- Use it for small functions and accessors. It replaces the C macro, and unlike a macro it is type-checked.

## **10**

**What are the keywords `const` and `static` doing?**

- `const` makes an object read-only after its initialization, so a later write is a compile error.
- On a parameter, `const T &` avoids the copy and forbids modification. On a member function, the trailing `const` promises the object is not modified, which is why `void draw() const` can be called on a `const` object.
- `static` at namespace scope gives internal linkage: the name is private to the translation unit. `static const float PI` in `circle_functions.cpp` is both.
- `static` inside a function gives the variable the lifetime of the whole program and initializes it once. `double static width = 1, height = 1.5` in `glDraw` and `int static flag = 0` in `Home::zoom` rely on exactly this.
- `static` in a class declares one member shared by every object, or a member function without `this`.

## **11**

**What is an Object Oriented Programming language?**

- A language that lets the programmer decompose a program by type instead of by function: state and the operations on it are declared together in a class.
- It supports encapsulation (the representation is private and only the methods touch it), inheritance (a class reuses another), and polymorphism (one call reaches different implementations by the object's type).
- The decomposition rule changes: instead of "what does the program do", the question becomes "which objects exchange which messages".

## **12**

**When specifying a class, what should be defined first, the attributes or the methods?**

- The methods. The public part of the class is the contract, and it must be describable without listing the attributes.
- The attributes are the implementation. Writing them first tends to freeze the representation before the operations are known.
- `Home` shows the intended order in the header: constructor, destructor, `draw`, `zoom` are public; `p`, `w`, `h`, `o`, and `sh[5]` appear after the `private:` label.

## **13**

**What is the difference between public, private and protected?**

- Public: reachable from any code that has the object.
- Private: reachable only by the class's own members.
- Protected: reachable by the class's members and by the derived classes.
- The three appear together in `animal.h`: `grass` is protected because `Cow` and `SickCow` use it, while `med` in `SickCow` is private because nothing else does.
- `Shape` puts `r`, `g`, `b` in the protected section: `Shape` itself never draws, but `Rectangle::draw` and `Triangle::draw` need the colour.

## **14**

**What are the constructor and destructor?**

- The constructor runs when an object is created and must leave it in a valid state. It has the class's name and no return type.
- The destructor runs when the object is destroyed, including through `delete` and on leaving the scope. It releases whatever the constructor acquired.
- `Zoo` shows the pair: the constructor allocates `a` and every animal, the destructor deletes each element before the array.
- A destructor must be `virtual` in a class used through a base pointer. `figures.h` declares `virtual ~Shape() = 0;` and `figures.cpp` must still define it, because derived destructors call it.

## **15**

**What are inheritance and polymorphism?**

- Inheritance: `class Rectangle : public Shape` declares that `Rectangle` is a `Shape`, so it contains the base part and can be used wherever a `Shape` is expected.
- Polymorphism: a virtual function whose implementation is chosen from the object's real type rather than the pointer's declared type.
- `Home` holds `Shape *sh[5]`, four `Rectangle` and one `Triangle`. `Home::draw` calls `sh[i]->draw()` inside a loop and reaches the right body in each case.
- The mechanism is a per-object pointer to the class's table of functions; the call loads the entry and jumps.

## **16**

**What are the benefits of using inheritance and polymorphism?**

- One loop replaces a `switch` on the type. `Tamer::Feed(Animal *a)` accepts every species with one signature.
- Reuse without copying: `SickCow` gets `grass`, `eat` and `speak` from `Cow` and only replaces what differs.
- Extension without modification: a new derived class needs no change in the loops that walk the base pointer.
- The interface is stated once. A caller that only knows `Shape` cannot depend on the parts of `Rectangle` that may change.

## **17**

**What is the diamond problem?**

- `class D : public B1, public B2` where both `B1` and `B2` derive from `A`. `D` then contains two `A` subobjects.
- The member `x` of `A` is ambiguous through `D`: `d.x` does not compile, and `d.B1::x` and `d.B2::x` are different objects.
- In memory the object holds both branches, each with its own copy of the shared base.
- The fix is virtual inheritance, `class B1 : virtual public A`, which leaves one shared subobject. Then the most derived class initializes the virtual base, and the conversion from `B1*` to `A*` needs a run-time adjustment.
- The decision belongs to the design phase. In this course all the hierarchies are single, so no diamond appears.

## **18**

**How to use a template?**

- Declare the parameter, then use the name as if it were a type:

```cpp
template <class TYPE>
class Complex {
 public:
  Complex() { R = I = static_cast<TYPE>(0); }
  Complex(TYPE real, TYPE img) { R = real; I = img; }
 private:
  TYPE R, I;
};
```

- Instantiate it by giving the type: `Complex<double> a(3.123, 4.9876);`, `Complex<int> b;`, and `typedef Complex<char> CComplex;` for a fixed alias.
- Each instantiation is a distinct type. `Complex<int>` does not convert to `Complex<double>`.
- Only the members that are used are instantiated, so an unused member is not compiled until it is called.
- Every operation used inside the body must exist for `TYPE`. `Complex<char>` works because `+` and `<<` are defined for `char`.
- For general use the declaration and the definition must both be visible, so they go in a header. The local `template/complex.cpp` keeps everything in one file because it has one translation unit.

## **19**

**How to use an iterator?**

- An iterator is an object that refers to an element of a container and can be advanced. Its interface is the same for every container, so the loop does not depend on the container's implementation.
- Get a range with `begin()` and `end()`, dereference with `*`, advance with `++`, and compare with `!=`. `end()` is one past the last element and is never dereferenced.

```cpp
vector<int>::iterator it;
for (it = v2.begin(); it != v2.end(); ++it) {
  cout << *it << endl;
}
```

- The index form `for (i = 0; i < v.size(); i++)` works for a vector but not for a `set`, and `size()` is fast for a vector and slow for a list. The iterator removes both dependencies, which is why `iterator.cpp` can walk a `set` with the same loop shape.
- A range-based `for` is the same thing written shorter: `for (const Square &window : windows)` uses `begin()` and `end()` internally.
- An iterator is invalidated by operations that reallocate or erase the storage, which is the "potential issues with the iterator" mentioned for `deque`.

## **20**

**How to use the algorithm functions from the STL?**

- Include `<algorithm>`. The functions take an iterator range, not a container, so they work with any container that provides the right iterators.
- They return a value or an iterator: `count` returns a number, `find` returns an iterator to the first match or `end()` if there is none.
- The standard set named in the notes is `sort`, `shuffle`, `find` with a condition, and `partition`. Any of them can take a comparison or a predicate instead of the default.
- Two examples from the lectures:

```cpp
int nbcolors = count(colorvect.begin(), colorvect.end(), "red");
```

```cpp
vector<string>::iterator it = find(colorvect.begin(), colorvect.end(), "black");
if (it != colorvect.end()) {
  cout << *it << endl;
}
```

- The gain is that the loop disappears: the intent is the function name, and the traversal is written once in the library instead of in every program. The programs in this repository so far use containers and adaptors (`std::array`, `std::stack`, `std::queue`) but not the algorithm functions.

## **21**

**Can you understand the small home sample code, and answer all the questions following the code?**

The sample is `class_notes/class3/home/`: `figures.h` and `figures.cpp` define `Point`, the abstract `Shape`, and the concrete `Rectangle` and `Triangle`; `home.h` and `home.cpp` define `Home`; `main.cpp` is the GLUT driver.

**Why is the static keyword used in both the `glDraw` and `zoom` functions?**

- Both are local statics inside a function, so they are initialized once and keep their value for the whole program.
- In `glDraw`, `double static width = 1, height = 1.5, owidth = .175;` must survive between frames. GLUT calls `glDraw` again for every redisplay, so without `static` the three sizes would return to 1, 1.5, and .175 on each call and the house could never grow.
- In `Home::zoom`, `int static flag = 0;` remembers whether the house is currently growing or shrinking. Without `static`, `flag` would be 0 at every call, the `flag == 0` branch would always be taken, and the house would only ever zoom out.
- Neither is a `static` data member and neither is internal linkage. They are function-local objects with static storage duration.

**Why were pointers used in the `zoom`, `zoomin` and `zoomout` functions?**

- Because the functions must modify variables that belong to the caller. Arguments are passed by value, so `double width` would be a copy and `width /= 1.01` would change nothing that the caller can see.
- `Home::zoom` receives `&width`, `&height`, `&owidth` from `glDraw`, and writes `*width = w;` so the next `Home` construction uses the new size.
- `zoomin` and `zoomout` are private helpers that must write the same three caller variables, so they take the same pointer parameters.
- An alternative would be to store `w`, `h`, `o` in `Home` and let the driver ask for them. The pointer version keeps the state in the driver, which is what the exercise demonstrates.

**How were inheritance and polymorphism used?**

- `Shape` is abstract: `draw` is pure virtual, and the destructor is pure virtual but defined out of line in `figures.cpp`.
- `Rectangle` and `Triangle` derive from `Shape` and implement `draw` with `glColor3f` followed by `GL_QUADS` and `GL_TRIANGLE_STRIP`.
- `Home` stores `Shape *sh[5]`, so one array holds two different types, four rectangles and one triangle.
- `Home::draw` calls `sh[i]->draw()` once per element and reaches the right implementation. There is no type test, and adding a third shape class requires no change to `Home::draw`.
- `Home::~Home` deletes through `Shape *`, which is only correct because `~Shape` is virtual.

**Comment the choices of public or private attributes and methods.**

- `Home`: `draw` and `zoom` are public because they are what the driver calls. `p`, `w`, `h`, `o`, and `sh[5]` are private because they are the representation and the ownership. `zoomin`, `zoomout`, and `paint` are private helpers; `paint` is private because choosing a random colour is an implementation detail that no caller should select.
- `Shape`: `draw` is public because it is the contract; `~Shape` is public because callers delete through `Shape *`; `r`, `g`, `b` are protected because the base never draws but the derived `draw` methods need the colour.
- `Rectangle` and `Triangle`: the constructor is public, with default arguments so a shape can be created without listing every value. `p1`, `p2`, `p3` are private because no caller needs the corners; `draw` needs only the colour it already holds.

**How is the keyword `#ifndef` used?**

- As an include guard:

```cpp
#ifndef __FIGURES_H__
#define __FIGURES_H__
// declarations
#endif
```

- The first time the header is included the macro is undefined, so the body is compiled and the macro is defined. Any later inclusion in the same translation unit sees the macro defined and skips the body.
- Without it, `figures.h` reached through both `home.h` and `home.cpp` would define `class Shape` twice in one translation unit, which is a redefinition error.
- The name must be unique per header. `__FIGURES_H__` and `__HOME_H__` start with underscores, which the standard reserves; `FIGURES_H_` is the safer form used by `circle.h` and `animal.h`.
