# dsa

Data structures and algorithms practice in C, built with CMake.

Each problem lives in its own directory with a solution, a header, and a test
runner. Reusable data structures live in [`utils/`](utils/) and are shared
across problems as a static library.

## Layout

```
dsa/
├── CMakeLists.txt          # top-level: shared flags + subdirectories
├── utils/                  # shared library (utils)
│   └── priority_queue.{c,h}
└── 505_the_maze_two/       # one directory per problem
    ├── 505_the_maze_two.{c,h}
    └── 505_the_maze_two_tests.c
```

## Requirements

- CMake ≥ 4.2
- A C11 compiler with AddressSanitizer (Apple Clang / Clang / GCC)

## Building & testing

Configure once (regenerate after changing any `CMakeLists.txt`):

```sh
cmake -S . -B build
```

Build and run a single problem's tests:

```sh
cmake --build build --target maze_two_tests
./build/505_the_maze_two/maze_two_tests
```

Build everything:

```sh
cmake --build build
```

All targets are compiled with **AddressSanitizer** and debug info, so memory
bugs (overflows, leaks, use-after-free) are caught at runtime during testing.

## Adding a new problem

1. Create `NNN_problem_name/` with `NNN_problem_name.{c,h}` and a
   `NNN_problem_name_tests.c` that provides `main()`.
2. Add a `CMakeLists.txt` there:
   ```cmake
   add_executable(problem_name_tests NNN_problem_name.c NNN_problem_name_tests.c)
   target_link_libraries(problem_name_tests PRIVATE utils)
   ```
3. Add `add_subdirectory(NNN_problem_name)` to the top-level `CMakeLists.txt`.
4. `cmake -S . -B build && cmake --build build --target problem_name_tests`

## Problems

| # | Problem | Source |
|---|---------|--------|
| 505 | The Maze II | [`505_the_maze_two/`](505_the_maze_two/) |
