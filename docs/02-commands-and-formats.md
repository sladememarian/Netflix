# Commands and Output Formats

Input is read line by line. All errors use `Error: ...`.

## Console commands

| Command | Behavior |
|---|---|
| `Help` / `help` | Prints the available commands. |
| `Exit` / `exit` / `Quit` / `quit` | Stops the program. Handled by `main`, not by `NetflixSystem`. |

In an interactive terminal the program shows a Netflix-style `N` intro, a `>>` prompt,
and colored output. The colors are based on line content: errors are red, headers
magenta, counts yellow, movie info cyan, numeric results green, and details gray.

When stdin or stdout is redirected, the intro, prompt and colors are disabled and the
program writes plain text only. This is what the tests and scenario files compare.

## Catalog

| Command | Behavior |
|---|---|
| `AddMovie id name category year rating` | Adds a movie. Duplicate id: `Error: movie id already exists` |
| `DeleteMovie movie_id` | Removes the movie and all its occurrences in every history. Missing: `Error: movie not found` |
| `FindMovie movie_id` | Full info line. Missing: `Error: movie not found` |
| `PrintCatalogSorted` | `id: name (year) - rating`, ascending id |

`FindMovie` output:

```
id: 2, name: Inception, category: SciFi, year: 2010, rating: 8.8, views: 0
```

A movie name may contain spaces. The parser takes the last three tokens as `category`, `year`, `rating`.

## Users and history

| Command | Behavior |
|---|---|
| `AddUser id name` | Adds a user. Duplicate: `Error: user id already exists` |
| `WatchMovie user_id movie_id` | Appends to history and `views++`. Errors: `Error: movie not found`, `Error: user not found` |
| `UndoWatch user_id` | Removes the last history item, prints its full info. `views` is not decreased. Errors: `Error: history is empty`, `Error: user not found` |
| `PrintHistory user_id` | Oldest to newest: `position: name (year) - rating` |

`UndoWatch` prints the same full-info format as `FindMovie`.

## Top K

`TopKMovies k metric`

- `metric` is `rating` or `views`.
- Output: `rank: name - value`.
- Ties: smaller id first.
- `k` greater than the number of movies prints all movies.
- `k <= 0`: `Error: invalid k`.
- Invalid metric: `Error: invalid metric`.

## Sorting

`SortMovies field order`

- `field`: `rating`, `views`, `year`.
- `order`: `asc`, `desc`.
- Output: `id: name - sortedFieldValue`.
- Invalid field or order: `Error: invalid parameters`.
- Ties on the field: smaller id first.

## Bonus: order statistics

`MovieAtRank k metric`

- Output: `rank: name - value`.
- `k < 1` or `k > number of movies`: `Error: invalid rank`.
- Invalid metric: `Error: invalid metric`.

`CountInRange metric low high`

- Closed range `low <= metric <= high`.
- Prints `Count: x`, then every movie in rank order.
- The number at the start of each line is its global rank.
- `low > high`: `Error: invalid range`.
- Invalid metric: `Error: invalid metric`.
- No movie in range prints only `Count: 0`.

## Debug

`PrintStructures` prints:

- every catalog AVL node: id, name, year, rating, views, height, left/right ids;
- every user and every history node with `prev`/`next` links;
- both order-statistics trees: key, id, `subtree_size`, height, left/right links.

The Top K heap is built and destroyed inside each `TopKMovies` query, so there is no persistent heap state to print.

## Small assumptions

The PDF leaves some formats open. This project uses:

- `Error: invalid k` for `TopKMovies k <= 0`;
- `Error: invalid metric` for a bad metric in `TopKMovies`;
- `id: name - value` for `SortMovies`;
- full movie info for `UndoWatch`;
- `Error: invalid user id` for a user id outside `[1, 10000]` (not graded in the PDF);
- `Error: unknown command` for an unknown command name.
- `Help` lists the commands; it never changes the data structures.
- Ratings are printed with the default C++ formatting (`8.8`, `8`, `7.5`).
