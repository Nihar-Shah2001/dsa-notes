---
tags:
  - stl
  - algorithms
---
# Sorting and Searching

Works on sorted ranges for the binary-search family.

| Algorithm                | Does                                                         | Time         | Needs                                          |
| ------------------------ | ------------------------------------------------------------ | ------------ | ---------------------------------------------- |
| `sort(f, l[, cmp])`      | sort                                                         | O(n log n)   | random access                                  |
| `stable_sort`            | sort, equal elements keep their order                        | O(n log n)   | random access                                  |
| `partial_sort(f, m, l)`  | smallest `m - f` elements sorted at the front                | O(n log k)   | random access                                  |
| `nth_element(f, nth, l)` | puts the n-th element in place, smaller before, larger after | O(n) average | random access                                  |
| `is_sorted`              | check                                                        | O(n)         | forward                                        |
| `binary_search(f, l, x)` | bool: is x present                                           | O(log n)     | forward (O(log n) steps only if random access) |
| `lower_bound(f, l, x)`   | first element `>= x`                                         | O(log n)     | forward (as above)                             |
| `upper_bound(f, l, x)`   | first element `> x`                                          | O(log n)     | forward (as above)                             |
| `equal_range(f, l, x)`   | pair of the two bounds                                       | O(log n)     | forward (as above)                             |

## Pitfalls

- The comparator must be a strict weak ordering. `<=` is wrong and can crash `sort`.
- `sort` is not stable; use `stable_sort` if equal elements must keep order.
- Binary search needs a range sorted with the same comparator.
- On `set` and `map`, use the member `lower_bound` (see Iterator Categories).

Back to [[Algorithms]]
