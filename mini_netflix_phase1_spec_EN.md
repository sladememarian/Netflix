# Data Structures Course Project, Fall 1405 (Iranian calendar): Mini Netflix
**Phase 1: Movie Catalog and Streaming Management System**
Instructor: Dr. Kohzadi

> Full English translation of the original Persian PDF spec. Nothing omitted except decorative images. Sections are numbered as in the original.

---

## 1. Introduction

Streaming services like Netflix handle large volumes of data daily (movies, users, watch history, usage stats). In this project you design and implement a simplified version of the core of such a system.

The main goal is NOT just building a working application. You are expected to **choose the better data structure for each problem, based on the real requirements of the system**.

For each part, two candidate options are given (see the per-section tables). You must:
- Analyze both options by **time complexity**.
- Compare their **space complexity**.
- Choose the most suitable data structure for that part's required operations.
- **Implement only the chosen data structure.**
- In the **design report**, explain why the chosen option is better and why the other was not chosen.

**Note:** The project has two phases. Phase 2 covers Hash Table, prefix search, advanced data structures and a recommendation system, and will be built **directly on Phase 1 code**. Write clean, modular, extensible code from the start.

---

## 2. Implementation Rules

### 2.1 Ban on built-in data structures
Built-in data structures and containers of the language are forbidden. Not allowed, for example:
- C++: STL
- Java: `java.util.*` (using a plain list/array is fine)
- Python: `set`, `dict` and similar (using a list is fine)

All required data structures must be implemented from scratch.

### 2.2 ID ranges
- `movie_id` ∈ [1, 100000]
- `user_id` ∈ [1, 10000]

### 2.3 Input handling
Read commands line by line from input and process each immediately.

### 2.4 Error handling
All errors must be printed in exactly this format:
```
Error: {message}
```
The exact error text for each case is given in the relevant section.

### 2.5 Data structure choice
For each part implement only ONE of the proposed options. The other options are analyzed/compared theoretically in the report only. You must still master all options.

### 2.6 Displaying internal structures
The following command must be able to show the internal data structures at any moment:
```
PrintStructures
```
Its output must be complete enough to inspect the program's internal structure, including:
- Information stored in each node
- Each node's links to other node(s)
- State of the system's main data structures

It is used for debugging, inspecting internal structure, and grading.

---

## 3. System Entities

### Movie
Fields: `id`, `name`, `category`, `release_year`, `rating`, `views`.
- `rating` range: 0 to 10.
- Initial `views` = 0.

### User
Fields: `id`, `name`, `history_watch` (watch history).
The data structure for watch history is determined in Section 7.

*(Page 7 contains an illustrative "conceptual architecture" diagram: Users → Movie Catalog (central repository) ↔ Watch History (doubly linked list); Catalog Management (AVL tree), Top K Movies (heap on rating), Sorting Algorithms (quick/merge/heap/insertion sort shown as examples). The text spec is authoritative.)*

---

## 4. Command Summary

| Command | Function |
|---|---|
| `AddUser id name` | Add a new user |
| `AddMovie id name category year rating` | Add a new movie |
| `DeleteMovie movie_id` | Delete a movie and remove it from all users' histories |
| `FindMovie movie_id` | Show full info of a movie |
| `PrintCatalogSorted` | Show all movies in ascending id order |
| `TopKMovies k metric` | Show top k movies by rating or views |
| `WatchMovie user_id movie_id` | Record a user watching a movie |
| `UndoWatch user_id` | Remove the last movie in the user's history |
| `PrintHistory user_id` | Show user's watch history, oldest to newest |
| `SortMovies field order` | Sort movies by given field and order |
| `MovieAtRank k metric` | Show the k-th movie by a metric (**bonus**) |
| `CountInRange metric low high` | Count and show movies in a range (**bonus**) |
| `PrintStructures` | Show the system's internal data structures |

---

## 5. Part 1: Movie Catalog Management

Commands:
```
AddMovie id name category year rating
DeleteMovie movie_id
FindMovie movie_id
PrintCatalogSorted
```

**AddMovie**: adds a new movie. If a movie with the same id exists:
`Error: movie id already exists`

**DeleteMovie**: removes the movie from the catalog. Additionally, ALL occurrences of the movie must be removed from the watch history of ALL users. If the movie doesn't exist:
`Error: movie not found`

**FindMovie**: shows all info of the movie. If it doesn't exist:
`Error: movie not found`

**PrintCatalogSorted**: shows all catalog movies sorted by id ascending.

**Example**
```
> AddMovie 1 Interstellar SciFi 2014 8.6
> AddMovie 2 Inception SciFi 2010 8.8
> AddMovie 1 Tenet SciFi 2020 7.5
Error: movie id already exists

> FindMovie 2
id: 2, name: Inception, category: SciFi, year: 2010, rating: 8.8, views: 0

> PrintCatalogSorted
1: Interstellar (2014) - 8.6
2: Inception (2010) - 8.8
```

**Data structures to analyze**

| Option | Expected point in report |
|---|---|
| AVL Tree keyed by id | Complexity of main operations and the advantage of in-order (sorted) traversal for `PrintCatalogSorted` |
| Unsorted Dynamic Array | Cost of duplicate-id check, search and delete in an unsorted array |

---

## 6. Part 2: Top K Movies

Command: `TopKMovies k metric`

`metric` is one of: `rating` or `views`. Show the top k movies by that metric in **descending** order. If two movies tie on the metric, the one with the **smaller id** is shown first.

- If k exceeds the number of movies, print all movies.
- If k <= 0, print an appropriate error (exact text not specified).

**Example**
```
> TopKMovies 2 rating
1: Inception - 8.8
2: Interstellar - 8.6
```

**Data structures/methods to analyze:** Max Heap; Full Sort.

---

## 7. Part 3: User Watch History

Commands:
```
WatchMovie user_id movie_id
UndoWatch user_id
PrintHistory user_id
```

**WatchMovie**: appends the movie to the END of the user's history, and does `movie.views = movie.views + 1`.
Errors: movie missing → `Error: movie not found`; user missing → `Error: user not found`.

**UndoWatch**: removes the last movie in the user's history and prints its info. Removing via UndoWatch does NOT decrease `views`.
Errors: empty history → `Error: history is empty`; user missing → `Error: user not found`.

**PrintHistory**: prints the user's history from oldest to newest. User missing → `Error: user not found`.

**Relation to DeleteMovie**: when `DeleteMovie movie_id` runs, the movie must be removed from the catalog AND from all histories. A movie may be in the middle of a history, or watched multiple times by one user, so ALL occurrences must be removed from ALL users' histories.

**Data structures to analyze (per-user history):** Stack; Doubly Linked List.

---

## 8. Part 4: Sorting Movies

Command: `SortMovies field order`

- Valid `field`: `rating`, `views`, `year`
- Valid `order`: `asc`, `desc`
- If any parameter is invalid: `Error: invalid parameters`

**Algorithms to analyze:** Merge Sort; Quick Sort.

*(The output format for SortMovies is not specified in the spec.)*

---

## 9. Bonus Part: Order-Statistics Queries (optional, extra credit)

### 9.1 Goal
Given a catalog of 100,000 movies, the user asks "which movie is ranked 50,000th by rating?" or "how many movies have rating between 7 and 8?". You could re-sort everything each time, but the goal here is to answer without re-sorting, in **O(log n)**. Implement an **Augmented AVL Tree (Order-Statistics Tree)**.

### 9.2 Commands
```
MovieAtRank k metric
CountInRange metric low high
```
`metric` is only `rating` or `views`.

### 9.3 Ranking order
Movies are ranked by `metric` **descending** (rank 1 = highest value). If two movies have equal metric, the one with the **smaller id** gets the better (smaller) rank. Same rule as TopKMovies.

### 9.4 What to implement
**a) Two separate trees:** one for `rating`, one for `views`.

**b) Node key:** the key of each node is ONLY the metric value. In the first tree the key is `rating`; in the second it is `views`. Keys are not composite, and `id` plays no role in key or node ordering. The spec assumes input `rating` values are not duplicated.

**c) Node fields:** in addition to usual AVL info (key, height, left child, right child) keep `subtree_size` (number of nodes in the subtree, including itself). It must be correctly updated after Insert, Delete, and every Rotation.

**d) Staying in sync with the rest of the system:**

| Command | Action on the trees |
|---|---|
| AddMovie | Insert movie into both trees |
| DeleteMovie | Remove movie from both trees |
| WatchMovie | Since views changes, delete old key from the views tree and insert the new key |
| UndoWatch | No change needed (views isn't decreased) |

**e) Independence from Part 1:** these trees are separate from the catalog data structure. Even if Part 1 used an AVL or array, these two trees must be kept separately.

**f) Expected complexity:**
- `MovieAtRank`: O(log n)
- `CountInRange`: O(log n) to determine the count, and O(log n + m) to print the list, where m = number of movies in the range.

**Hint:** at each node, read the `subtree_size` of the left child. If k is less than or equal to it, go left; if k is exactly one more, this node is the answer; otherwise go right and subtract from k. For `CountInRange` you can compute the count with two rank lookups (rank of range start and end).

### 9.5 Input/Output format
**MovieAtRank**: prints the rank-k movie as `rank: name - metric_value`.

**CountInRange**: finds movies with `low ≤ metric ≤ high` (closed interval). First prints the count as `Count: x`, then the movies in rank order (descending). The number at the start of each line is the movie's rank in the whole catalog. If no movie is in range, only `Count: 0` is printed.

**Errors**

| Condition | Output |
|---|---|
| k < 1 or k greater than number of movies | `Error: invalid rank` |
| invalid metric | `Error: invalid metric` |
| low > high | `Error: invalid range` |

**Example** (assume these movies were added):
```
AddMovie 1 Interstellar SciFi 2014 8.6
> AddMovie 2 Inception SciFi 2010 8.8
> AddMovie 3 Tenet SciFi 2020 7.5
> AddMovie 4 Dunkirk War 2017 7.8
> AddMovie 5 Memento Thriller 2000 8.4

> MovieAtRank 1 rating
1: Inception - 8.8

> MovieAtRank 3 rating
3: Memento - 8.4

> MovieAtRank 1 views
1: Interstellar - 0

> CountInRange rating 7.5 8.4
Count: 3
3: Memento - 8.4
4: Dunkirk - 7.8
5: Tenet - 7.5

> MovieAtRank 9 rating
Error: invalid rank

> CountInRange rating 9 5
Error: invalid range
```
(Note: for views, all movies are 0, so the tie-break by smaller id puts Interstellar (id 1) at rank 1.)

`PrintStructures` must also show these two trees: for each node print at least the key, `subtree_size`, and links to children.

---

## 10. Bonus Part Report

In the design report, theoretically compare the Augmented AVL Tree you implemented with these two methods (do NOT implement them):
- **Method A (full sort):** before every query, sort all movies by metric, then take the rank-k element or scan the range.
- **Method B (heap):** build a Max Heap of the movies and, for `MovieAtRank`, do Max-Extract k times. For `CountInRange`, explain what problem this method has.

Comparison table (n movies, k = queried rank, m = output size):

| Method | MovieAtRank | CountInRange | Update cost (Add / Delete / views change) | Space | Chosen | Reason |
|---|---|---|---|---|---|---|
| Augmented AVL | … | … | … | … | ✗ / ✓ | … |
| Sort before each query | … | … | … | … | ✗ / ✓ | … |
| Heap + Extract | … | … | … | … | ✗ / ✓ | … |

---

## 11. Design Report

For each of the five parts, provide an analysis table of data structure/algorithm:
- Movie catalog
- Top K Movies
- Watch history
- Sorting
- Bonus part

Suggested format:

| Part | Option | Time | Space | Chosen | Reason |
|---|---|---|---|---|---|
| Part X | Option A | … | … | ✗ / ✓ | … |
| Part X | Option B | … | … | ✗ / ✓ | … |

Merely writing complexities is not enough. The student must justify the final choice based on the **real pattern of the system's operations**.

---

## 12. Special Cases and Edge Cases

Your implementation must correctly handle at least:
- DeleteMovie with nonexistent movie_id
- FindMovie with nonexistent movie_id
- WatchMovie with nonexistent movie_id
- WatchMovie with nonexistent user_id
- UndoWatch with nonexistent user_id
- PrintHistory with nonexistent user_id
- UndoWatch on an empty history
- TopKMovies with k greater than the number of movies
- TopKMovies with k <= 0
- SortMovies with invalid field
- SortMovies with invalid order
- CountInRange with low > high
- Deleting a movie that is in no user's history
- Deleting a movie that appears multiple times in one user's history

---

## 13. User Management

A user must be defined in the system before using history-related commands. Command:
```
AddUser id name
```
If the user id already exists:
`Error: user id already exists`

You may design the main user-management data structure to suit the user-id limits (user_id ≤ 10000), but built-in language containers remain forbidden.

---

## Deliverables

1. **Source code**: complete, runnable project code.
2. **Design report**: comparison of options for each part, time complexity, space complexity, final choice, reasoning and justification.

## Deadline
21 days after the release date. Late submissions are handled per course rules.

**Final note:** The goal is not merely building a simple movie management/streaming system. The goal is to learn how, for a real problem, to choose among several reasonable solutions the appropriate data structure or algorithm based on operation types, data size, time limits and memory limits.

---

## Ambiguities in the original spec (flagged for the implementer)

- Exact error text for `TopKMovies` with k <= 0 is only "appropriate error".
- Output formats of `UndoWatch` (prints the removed movie's info), `PrintHistory`, `SortMovies`, and `PrintStructures` are not precisely defined.
- Bonus: spec says rating keys are unique, but every movie starts with `views = 0`, so the views tree will have duplicate keys; ties must be ranked by smaller id.
- `AddUser`, `AddMovie` argument validation (e.g., rating outside 0-10, id outside range) is not specified.
