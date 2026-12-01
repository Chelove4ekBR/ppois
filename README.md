# PPOIS Labs

## Structure

| Lab | Language | Contents                                                | Docs                                       |
|-----|----------|---------------------------------------------------------|--------------------------------------------|
| 1   | C++      | [Set](./lab1/Set), [Matrix](./lab1/Matrix)              | Doxygen, [Documentation](#documentation) |
| 2   | C++      | [TravelCompany](./lab2)                                  | Doxygen, [Documentation](#documentation) |
| 3   | C++      | [Computer](./lab3)                                  | Doxygen, [Documentation](#documentation) |
| 4   | C++      | [Sorting](./lab4/Sorting), [Graph](./lab4/Graph)        | Doxygen, [Documentation](#documentation) |

Each project has the same layout:

```
include/   class/template declarations (.h/.hpp/.tpp)
src/       class implementation (.cpp)
cli/       console menu (main.cpp)
tests/     unit tests (Catch2)
```

## Requirements

- C++17 compiler (g++)
- [CMake](https://cmake.org/) 3.31+
- [Catch2](https://github.com/catchorg/Catch2) v3 — unit tests
- [gcovr](https://gcovr.com/) — code coverage
- [cppcheck](https://cppcheck.sourceforge.io/) — static analysis
- [Doxygen](https://www.doxygen.nl/) — documentation

## Build and run

From the project directory:

```bash
cmake -B build
cmake --build build
```

Code coverage (the CI requires at least 90% of lines in `src/`, and `include/` for template-based Lab 4):

```bash
gcovr --root . --filter 'src/'
gcovr --root . --filter 'src/' --filter 'include/'
```

## Documentation

Generated with [Doxygen](https://www.doxygen.nl/).

The result in `docs/html`, open `docs/html/index.html` in a browser.

## Releases

Prebuilt binaries for Linux are published in [Releases](https://github.com/Chelove4ekBR/ppois/releases).
