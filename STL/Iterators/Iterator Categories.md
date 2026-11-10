---
tags:
  - stl
  - iterators
---
# Iterator Categories

Each category adds operations to the one before it. Algorithms state the weakest category they need.

| Category | Adds | Example container | Needed by |
|---|---|---|---|
| Input | read once, `++` | `istream_iterator` | `find`, `accumulate` |
| Output | write once, `++` | `back_inserter` | `copy` (destination) |
| Forward | multi-pass | `forward_list`, `unordered_*` | `unique`, `remove`, `rotate` |
| Bidirectional | `--` | `list`, `set`, `map` | `reverse` |
| Random access | `+ n`, `- n`, `<`, `[]` | `vector`, `deque`, `array`, `string` | `sort`, `nth_element`, heap functions |
| Contiguous (C++20) | elements adjacent in memory | `vector`, `array`, `string` | pointer interop |

## Consequences

- `std::sort(l.begin(), l.end())` does not compile for `list` (needs random access). Use `l.sort()`.
- `std::lower_bound` compiles on `set` iterators but is O(n) because advancing is linear. Use `s.lower_bound(x)`.
- `it + k` works only for random access. Use `std::next(it, k)` otherwise (see Iterator Helpers).

Back to [[Iterators]]
