---
tags:
  - stl
  - iterators
---
# Iterator Invalidation

After an invalidating operation, using the iterator, or a reference or pointer into the container, is undefined behaviour.

| Container | Insert | Erase |
|---|---|---|
| `vector` | all invalid if it reallocates; otherwise only at and after the position | at and after the position |
| `deque` | all iterators invalid; references to existing elements stay valid if inserting at either end | all invalid if erasing in the middle; at an end, only the erased element |
| `list`, `forward_list` | none | only the erased element |
| `set`, `map` (and multi) | none | only the erased element |
| `unordered_*` | all iterators invalid if it rehashes; references stay valid | only the erased element |

## Rules of thumb

- Erase in a loop with the returned iterator: `it = c.erase(it);` else `++it`.
- `reserve` up front on a `vector` to keep iterators valid while appending.
- After `push_back` in a loop over a `vector`, index with `i` instead of holding iterators.

Based on the cppreference "Iterator invalidation" table; check it for the full per-function rules.

Back to [[Iterators]]
