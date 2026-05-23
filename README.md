# Student Grade Calculator

A small C++17 console application that lets you record students, enter their
subject scores, and print a per-student grade report (average, highest,
lowest, letter grade, and pass/fail status).

The project is split into a few small files so it's easy to extend or reuse
individual pieces.

## Project layout

```
StudentGradeCalculator/
├── Student.h            # Student class declaration (data container)
├── Student.cpp          # Student class implementation
├── GradeCalculator.h    # Pure functions for grade statistics
├── GradeCalculator.cpp  # Implementation of those functions
├── main.cpp             # Interactive CLI driver
├── Makefile             # Build script for g++ / MinGW / clang++
└── README.md            # This file
```

### Module responsibilities

- **`Student`** — holds a name, a numeric ID, and an ordered list of
  `(subject, score)` pairs. No arithmetic lives here.
- **`GradeCalculator`** — a `namespace` of stateless helpers
  (`average`, `highest`, `lowest`, `letterGrade`, `isPassing`). Pure
  functions, easy to unit-test.
- **`main`** — all the `std::cin` / `std::cout` lives here, so the other
  modules stay free of I/O.

## Grading scale

| Average    | Letter |
|------------|--------|
| `>= 90.0`  | A      |
| `>= 80.0`  | B      |
| `>= 70.0`  | C      |
| `>= 60.0`  | D      |
| `< 60.0`   | F      |

A student passes if their average is `>= 60.0`.

## Building

### With `make` (Linux, macOS, or MinGW on Windows)

```sh
make
./grade_calculator       # Linux / macOS
.\grade_calculator.exe   # Windows
```

### With g++ directly

```sh
g++ -std=c++17 -Wall -Wextra -O2 main.cpp Student.cpp GradeCalculator.cpp -o grade_calculator
```

### With MSVC (Developer Command Prompt)

```cmd
cl /std:c++17 /EHsc main.cpp Student.cpp GradeCalculator.cpp /Fe:grade_calculator.exe
```

## Using the program

Run the executable. You'll get a prompt:

```
==================================================
  Student Grade Calculator
==================================================
Enter '1' to add a student, '2' to print all reports, '0' to quit.
>
```

- **`1`** — add a student. You'll be asked for a name, then a number of
  subjects, then a `(subject name, score)` pair for each one.
- **`2`** — print a full grade report for every student you've entered so far.
- **`0`** — quit.

### Sample session

```
> 1
Student name: Alice Smith
How many subjects? 3
  Subject 1 name: Math
  Subject 1 score (0-100): 92
  Subject 2 name: English
  Subject 2 score (0-100): 85
  Subject 3 name: History
  Subject 3 score (0-100): 78
Added Alice Smith (ID 1001).

> 2

==================================================
  Grade Report: Alice Smith (ID 1001)
==================================================
  Math                  92.00
  English               85.00
  History               78.00
--------------------------------------------------
  Average : 85.00
  Highest : 92.00
  Lowest  : 78.00
  Grade   : B
  Status  : PASS
```

## Extending the project

Some natural next steps if you want to keep building on this:

- Add a `loadFromCsv` / `saveToCsv` helper so students persist between runs.
- Add weighted scores (e.g., final exam counts double).
- Add a unit-test target — `GradeCalculator` is pure, so it's trivial to test
  with a framework like Catch2 or GoogleTest.
- Replace the menu loop with command-line arguments for batch use.
