# Design Choices (Short Version)

`n` = number of movies, `k` = requested rank/count, `L` = one user's history length,
`U` = number of users, `H` = total history entries.

## Part 1: Movie catalog

| Option | Add | Find | Delete | Sorted print | Space | Chosen |
|---|---|---|---|---|---|---|
| AVL by id | O(log n) | O(log n) | O(log n + U + H) | O(n) | O(n) | Yes |
| Unsorted dynamic array | O(n) duplicate check | O(n) | O(n) + shift | O(n log n) sort | O(n) | No |

The real workload is full of lookups (`FindMovie`, duplicate checks, delete) on up to 100,000 movies.
AVL keeps them logarithmic and gives sorted output for free with in-order traversal. An unsorted array makes the duplicate check and find linear, and still needs a sort before printing.

## Part 2: Top K

| Option | Time | Space | Chosen |
|---|---|---|---|
| Max heap | O(n) build + O(k log n) extracts = O(n + k log n) | O(n) | Yes |
| Full sort | O(n log n) every query | O(n) (merge) | No |

`k` is usually much smaller than `n`. A heap pays only for the k values we actually print. Full sort always pays `n log n`, even for `k = 1`.

## Part 3: Watch history

| Option | Append | Undo | Delete all occurrences | Space | Chosen |
|---|---|---|---|---|---|
| Stack | O(1) | O(1) | O(L) rebuild per user | O(L) | No |
| Doubly linked list | O(1) with tail | O(1) with tail | O(L) in-place walk per user | O(L) | Yes |

`DeleteMovie` must remove a movie from the middle of a history, often several times.
A stack can only touch its top, so it needs a rebuild. A doubly linked list can unlink any node and still supports O(1) append/undo through head and tail.

## Part 4: Sorting

| Algorithm | Best/avg | Worst | Space | Stable | Chosen |
|---|---|---|---|---|---|
| Merge sort | O(n log n) | O(n log n) | O(n) | Yes | Yes |
| Quick sort | O(n log n) | O(n^2) | O(log n) avg | No | No |

Input can already be sorted or nearly sorted. Quick sort can degrade to O(n^2) with a bad pivot.
Merge sort guarantees O(n log n) in the worst case, and stability keeps equal-field movies in a predictable order (we still use id as the explicit tie-breaker).

## Bonus: order statistics

| Method | MovieAtRank | CountInRange | Update cost | Space | Chosen |
|---|---|---|---|---|---|
| Augmented AVL | O(log n) | O(log n + m) | O(log n) | O(n) | Yes |
| Sort before each query | O(n log n) | O(n log n + m) | O(1) update, expensive queries | O(n) | No |
| Heap + Extract | O(n + k log n) | O(n) scan or O(n log n) pops; no rank support | O(log n) insert, hard delete | O(n) | No |

The PDF asks for rank and range queries in O(log n) without re-sorting. Only the augmented AVL can do both.
A heap only exposes the maximum; a range query would have to scan the whole array or pop many elements and destroy the heap.

## Tie rule

TopK, MovieAtRank and CountInRange rank by metric descending, then movie id ascending.
The bonus trees use id only as a tie-breaker when two metric values are equal (needed because `views` starts at 0 for every movie).
