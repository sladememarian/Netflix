# Testing

Run everything:

```
.\build.ps1 -RunTests
```

On Linux/macOS: `make test`.

## C++ tests

| File | What it checks |
|---|---|
| `tests/test_catalog.cpp` | AVL insert, duplicate id, find, sorted in-order, delete leaf / one child / two children, empty tree, stable `Movie*` pointers after delete |
| `tests/test_history.cpp` | push back, undo, remove all occurrences (head + middle + duplicates), remove missing id, clear |
| `tests/test_topk_sort.cpp` | heap order with ties, views order, merge sort by rating/views/year in both directions, tie by id, empty/single arrays |
| `tests/test_bonus.cpp` | rank queries, range count, range print + global ranks, views ties, `remove` + re-insert after `views` changes, invalid rank, `subtree_size` in structure output |
| `tests/test_system.cpp` | exact command outputs for the PDF sample, user/history errors, delete cleanup, TopK/Sort validation, bonus sample, `Help`, PrintStructures markers |

`tests/test_common.h` is a tiny CHECK/CHECK_EQ harness.

The interactive intro, prompt and colors are intentionally not tested: they only run
when stdin/stdout are terminals. Redirected runs use the plain `ConsoleUI` path and
still match every scenario `.out` file byte for byte.

## Input scenarios

Each `.in` file is piped into the program; the matching `.out` file is the captured result.

| Scenario | Demonstrates |
|---|---|
| `spec_example.in/.out` | the catalog and bonus examples from the PDF |
| `full_flow.in/.out` | users, watches, undo, sort, delete, every error type, PrintStructures |
| `multiword.in/.out` | movie/user names with spaces |
| `avl_delete_stress.in/.out` | deleting an AVL root with two children, then rank/range/TopK still correct |
| `views_ties.in/.out` | duplicate `views` keys, tie by id, updates after watches |
| `undo_views.in/.out` | UndoWatch does not decrease `views` |
| `bonus_report.in/.out` | the exact input/output used in the separate Persian bonus report |

Run one scenario:

```
Get-Content tests/scenarios/bonus_report.in | .\build\mini_netflix.exe
```

## PDF edge case checklist

| Edge case | Where it is covered |
|---|---|
| DeleteMovie nonexistent id | `test_system.cpp` scenario 1, `full_flow.in` |
| FindMovie nonexistent id | `test_system.cpp` scenario 1 |
| WatchMovie nonexistent movie | `test_system.cpp` scenario 2 |
| WatchMovie nonexistent user | `test_system.cpp` scenario 2 |
| UndoWatch nonexistent user | `test_system.cpp` scenario 2 |
| PrintHistory nonexistent user | `test_system.cpp` scenario 2 |
| UndoWatch empty history | `test_system.cpp` scenario 2 |
| TopK k > number of movies | `test_system.cpp` scenario 4 |
| TopK k <= 0 | `test_system.cpp` scenario 4 |
| SortMovies invalid field | `test_system.cpp` scenario 4 |
| SortMovies invalid order | `test_system.cpp` scenario 4 |
| CountInRange low > high | `test_system.cpp` bonus scenario |
| Delete movie with no history | `test_system.cpp` scenario 1 (`DeleteMovie 1`) |
| Delete movie many times in one history | `test_system.cpp` scenario 3 |
| Bookmark/rank ties (smaller id first) | `test_topk_sort.cpp`, `test_bonus.cpp`, `views_ties.in` |
