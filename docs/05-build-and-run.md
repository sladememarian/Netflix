# Build and Run

## Windows (PowerShell + MinGW g++)

Build the program and the tests:

```
.\build.ps1
```

Build and run the tests:

```
.\build.ps1 -RunTests
```

Run the program:

```
Get-Content tests\scenarios\spec_example.in | .\build\mini_netflix.exe
```

Interactive mode: run `.\build\mini_netflix.exe` with no redirection. It shows the
Netflix-style `N` intro, a colored `>>` prompt, and `Help` / `Exit` support.
Command output is colored by content. Ctrl+Z and Enter also ends input.

## Linux / macOS

```
make
make test
./build/mini_netflix < tests/scenarios/spec_example.in
```

## Compiler

Any C++11 compiler works. The project uses no STL containers: only `string`, `iostream`
and `sstream` for input/output and parsing. All trees, the heap, the linked list and the
sort are written from scratch.

## Output stream

`NetflixSystem` writes to an `ostream&`. `main` passes a reusable `ostringstream`;
`ConsoleUI` then prints that text with colors in a terminal, or plainly when output is
redirected. Tests pass their own `ostringstream` to compare the exact plain output.
