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

Interactive mode: run `.\build\mini_netflix.exe` and type commands, then Ctrl+Z and Enter.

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

`NetflixSystem` writes to an `ostream&`. The program passes `cout`; tests pass an
`ostringstream` to compare the exact output.
