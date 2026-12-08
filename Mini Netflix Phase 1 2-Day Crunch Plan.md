# Mini Netflix Phase 1: 2-Day Crunch Plan

A short plan for finishing the Data Structures project in 2 days. The goal is a **correct core** and a **short report**. **Skip the bonus** unless you finish early.

## Cut list

- **Skip the bonus section entirely** (MovieAtRank, CountInRange). It is optional and the most expensive part.
- **Report:** short tables, 2-3 sentences of justification per section. Write it in small pieces as you finish each part.
- **Simplify where the spec allows:**
  - Users: plain array of size 10,001.
  - Heap for TopK: build once per query, extract k times.
  - Merge sort on a plain array of movie pointers.

## Day 1: Core system (about 8-9 hours)

| Block | Work |
| --- | --- |
| **Hour 1** | Pick your language. Set up the input loop, line parsing and one place for all error strings. Settle small unknowns by assumption (e.g. `Error: invalid k`). |
| **Hours 2-4** | **AVL tree by id**: insert, delete, find, in-order. Wire up `AddMovie`, `FindMovie`, `DeleteMovie`, `PrintCatalogSorted`. This is the hardest part, so do it first and test it well. |
| **Hours 5-6** | **Users + doubly linked list**: `AddUser`, `WatchMovie` (views + 1), `UndoWatch` (no views decrement), `PrintHistory`. |
| **Hour 7** | **DeleteMovie cleanup**: walk every user's list and remove all occurrences. |
| **Hour 8** | Test all error messages and the history edge cases. |

By the end of Day 1, 8 of the 12 commands should work.

## Day 2: Remaining features + report (about 8-9 hours)

| Block | Work |
| --- | --- |
| **Hours 1-2** | **TopKMovies** with a max heap. Order by value descending, then id ascending. Clamp k to n, and print an error for k ≤ 0. |
| **Hours 3-4** | **SortMovies** with merge sort. Validate field (rating, views, year) and order (asc, desc), with id as tiebreaker. |
| **Hour 5** | **PrintStructures**: print each node's data and links for the AVL tree, the lists, and the heap. |
| **Hours 6-7** | **Testing**: run every edge case in section 12 of the spec. Compare TopK and Sort results against each other as a sanity check. |
| **Hours 8-9** | **Design report**: one table per section with a short justification. |

## Report shortcuts

Use the same table for all 4 sections, and keep each justification to one idea:

| Option | Time | Space | Chosen? | Reason |
| --- | --- | --- | --- | --- |
| (name) | ... | ... | ✓ / ✗ | ... |

One-line justifications:

- **Catalog:** AVL gives O(log n) add/find/delete and a free sorted traversal. An array needs an O(n) duplicate check on every add.
- **TopK:** A heap gives O(n + k log n). Full sort is O(n log n) even for small k.
- **History:** Delete from the middle is needed, so a stack doesn't work. A doubly linked list gives O(1) undo and O(1) removal once you hold the node.
- **Sorting:** Merge sort is O(n log n) in the worst case and stable. Quick sort can hit O(n²) on sorted input.

## Rules for surviving 2 days

1. **Get something working first, then refine.** Commit working code at the end of each block.
2. **Don't polish.** Skip clever optimizations and extra classes.
3. **Test as you go.** Don't leave testing to the end.
4. **If you fall behind, drop in this order:** the PrintStructures format, extra tests, report detail. Never drop the core commands.
5. **Don't use any built-in containers.** This is the easiest way to lose marks.
