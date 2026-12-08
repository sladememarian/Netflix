# Architecture

The program reads one command per line and answers immediately. Every command is handled by `NetflixSystem`, which owns and coordinates all data structures.

## Folder layout

```
main/                  source code
  main.cpp             reads lines, calls NetflixSystem
  NetflixSystem.*      command parser + all command handlers
  CatalogAVL.*         Part 1: AVL tree keyed by movie id
  WatchHistory.*       Part 3: doubly linked list per user
  TopKHeap.*           Part 2: max heap for TopKMovies
  MergeSort.*          Part 4: stable merge sort
  OrderStatAVL.*       Bonus: augmented AVL (rank + range queries)
  Models.h             Movie struct, metric/sort enums
  User.h               user + history
  TextUtils.*          tokenizing and number formatting
tests/                 C++ tests and input/output scenarios
docs/                  short English documentation
report/                Persian design reports
```

## Main data flow

1. `main.cpp` reads a line with `getline`.
2. `NetflixSystem::processLine` splits the line on spaces.
3. The right handler runs (for example `AddMovie`).
4. The handler updates the structures and writes to the output stream.
5. `main` keeps reading until end of input.

`NetflixSystem` receives `ostream&` in its constructor. The real program passes `cout`; tests pass an `ostringstream` so output can be checked exactly.

## Ownership and pointers

- `CatalogAVL` owns every `Movie` object (`new Movie` on insert, `delete` on destroy).
- Watch history nodes and order-statistics nodes store `Movie*` but do **not** own them.
- `DeleteMovie` first removes the movie from both order-statistics trees and from every user history, then removes it from the catalog.
- When deleting an AVL node with two children, the catalog swaps `Movie*` pointers, not the movie data. This keeps every stored `Movie*` address stable for the history and the two bonus trees.

## Why it is easy to extend

- Each structure is a separate class with a small public interface.
- Commands are separate handler methods, not one giant `if` block with logic inside.
- The two bonus trees already exist, so Phase 2 can reuse them for recommendations or more statistics.
