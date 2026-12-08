# Mini Netflix - Data Structures Phase 1

A C++ command-line movie catalog and watch-history system for the Data Structures course project.
All core data structures are implemented from scratch. No STL containers are used.

## What is implemented

- Movie catalog with an AVL tree keyed by movie id (Part 1).
- Top K movies with a max heap (Part 2).
- Per-user watch history with a doubly linked list (Part 3).
- Stable merge sort for movie sorting (Part 4).
- Bonus: two augmented AVL order-statistics trees for rank and range queries.
- `PrintStructures` for inspecting the internal trees, users and list links.
- Interactive console: Netflix-style `N` intro, colored output, `>>` prompt, `Help` and `Exit`.
- Exact error messages from the spec and all listed edge cases.

Console colors, the intro and the prompt appear only in an interactive terminal.
When input or output is redirected, the program prints the same plain text used by
the tests and scenario files.

## Project layout

```
main/      C++ source code
tests/     unit tests and input/output scenarios
docs/      short English documentation
report/    Persian design reports
build/     compiled binaries (ignored by git)
```

## Build and run

Windows:

```
.\build.ps1
.\build\mini_netflix.exe
Get-Content tests\scenarios\spec_example.in | .\build\mini_netflix.exe
```

Run the program with no redirection to see the intro and colored prompt.
Type `Help` for commands and `Exit` to quit.

Tests:

```
.\build.ps1 -RunTests
```

Linux/macOS:

```
make
make test
./build/mini_netflix < tests/scenarios/spec_example.in
```

## Documentation

- `docs/01-architecture.md` - folder layout, data flow, pointer ownership.
- `docs/02-commands-and-formats.md` - every command and output format.
- `docs/03-design-choices.md` - time/space comparison and final choices.
- `docs/04-testing.md` - test files, edge-case checklist, scenarios.
- `docs/05-build-and-run.md` - build details.

## Reports

- `report/design-report.md` - Persian design report for all five parts with comparison tables.
- `report/bonus-report.md` - separate Persian report for the optional order-statistics part, including test outputs.

## Notes and assumptions

The PDF leaves a few output formats unspecified. The chosen formats are listed in
`docs/02-commands-and-formats.md`. The main ones:

- `TopKMovies` with `k <= 0`: `Error: invalid k`.
- `SortMovies`: prints `id: name - sortedValue`.
- `UndoWatch`: prints the removed movie's full info.
- `Help` prints the command list; `Exit` is handled by `main`.
- Ratings use normal C++ double formatting (`8.8`, `8`, `7.5`).

The bonus spec says rating keys are unique but every movie starts with `views = 0`.
The views tree therefore handles equal keys and breaks ties by smaller movie id,
which is exactly the ranking rule of the PDF.
