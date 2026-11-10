---
tags:
  - stl
  - algorithms
---
# Numeric Algorithms

Header: `<numeric>`.

| Algorithm | Does | Time |
|---|---|---|
| `accumulate(f, l, init)` | sum (or fold with an operator) | O(n) |
| `iota(f, l, start)` | fills with `start`, `start + 1`, ... | O(n) |
| `partial_sum(f, l, out)` | prefix sums | O(n) |
| `adjacent_difference(f, l, out)` | differences of neighbours | O(n) |
| `gcd(a, b)`, `lcm(a, b)` | C++17 | O(log min(a, b)) |
| `inner_product` | dot product | O(n) |

## Pitfall

The type of `init` fixes the accumulator type: `accumulate(v.begin(), v.end(), 0)` sums a `vector<long long>` in `int` and overflows. Use `0LL`.

Back to [[Algorithms]]
