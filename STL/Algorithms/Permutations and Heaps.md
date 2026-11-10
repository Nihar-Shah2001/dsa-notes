---
tags:
  - stl
  - algorithms
---
# Permutations and Heaps

| Algorithm | Does | Time | Needs |
|---|---|---|---|
| `next_permutation(f, l)` | next lexicographic permutation, returns false after the last (range wraps to sorted) | O(n) | bidirectional |
| `prev_permutation` | previous | O(n) | bidirectional |
| `make_heap`, `push_heap`, `pop_heap`, `sort_heap` | max-heap on a random-access range | O(n), O(log n), O(log n), O(n log n) | random access |
| `is_heap` | check | O(n) | random access |

## Notes

- To enumerate all permutations, sort first, then loop `do { ... } while (next_permutation(...));`. Duplicates are skipped automatically.
- `pop_heap` moves the top to the back; you then `pop_back` it yourself.
- For a ready-made heap interface see priority_queue.

Back to [[Algorithms]]
