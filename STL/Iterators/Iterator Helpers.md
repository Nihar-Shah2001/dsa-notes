---
tags:
  - stl
  - iterators
---
# Iterator Helpers

| Helper | Does | Time |
|---|---|---|
| `begin(c)`, `end(c)`, `cbegin`, `cend` | range endpoints (work on arrays too) | O(1) |
| `rbegin`, `rend` | reverse iteration | O(1) |
| `std::next(it, n)`, `std::prev(it, n)` | returns the moved iterator | O(1) random access, else O(n) |
| `std::advance(it, n)` | moves `it` in place | O(1) random access, else O(n) |
| `std::distance(a, b)` | number of steps from `a` to `b` | O(1) random access, else O(n) |

## Insert iterators

Used as the destination of `copy`, `transform` and similar, to grow a container instead of overwriting.

| Adaptor | Calls |
|---|---|
| `back_inserter(c)` | `push_back` |
| `front_inserter(c)` | `push_front` |
| `inserter(c, it)` | `insert` at `it` |

Back to [[Iterators]]
