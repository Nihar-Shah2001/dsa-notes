---
tags:
  - stl
  - algorithms
---
# Searching and Counting

Unsorted ranges. All are O(n) and need input or forward iterators unless noted.

| Algorithm | Does |
|---|---|
| `find(f, l, x)`, `find_if` | iterator to the first match, or `l` |
| `count(f, l, x)`, `count_if` | number of matches |
| `any_of`, `all_of`, `none_of` | predicate over the range |
| `min_element`, `max_element`, `minmax_element` | iterator to the extreme |
| `equal(f1, l1, f2)` | element-wise equality |
| `adjacent_find` | first pair of equal neighbours |
| `search(f1, l1, f2, l2)` | first occurrence of a subrange |
| `mismatch` | first position where two ranges differ |

Prefer the container's own `find` for `set`, `map` and `unordered_*`; the free `find` is O(n).

Back to [[Algorithms]]
