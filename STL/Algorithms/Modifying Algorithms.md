---
tags:
  - stl
  - algorithms
---
# Modifying Algorithms

| Algorithm | Does | Time | Needs |
|---|---|---|---|
| `reverse(f, l)` | reverse in place | O(n) | bidirectional |
| `rotate(f, mid, l)` | `mid` becomes the first element | O(n) | forward |
| `swap`, `iter_swap` | swap two values | O(1) | |
| `fill(f, l, x)` | assign x to all | O(n) | forward |
| `copy`, `copy_if` | copy to a destination | O(n) | input, output |
| `transform(f, l, out, op)` | apply op, write to out | O(n) | input, output |
| `replace`, `replace_if` | replace matches | O(n) | forward |
| `unique(f, l)` | collapse consecutive duplicates | O(n) | forward |
| `remove`, `remove_if` | move kept elements to the front | O(n) | forward |
| `partition(f, l, pred)` | pred-true elements first | O(n) | bidirectional |
| `stable_partition` | same, keeps relative order | O(n log n) or O(n) with extra memory | bidirectional |

## Erase-remove

`remove`, `remove_if` and `unique` do not shrink the container. They return the new logical end:

```cpp
v.erase(std::remove(v.begin(), v.end(), x), v.end());
v.erase(std::unique(v.begin(), v.end()), v.end());   // sort first to remove all duplicates
```

C++20 adds `std::erase(v, x)` and `std::erase_if(v, pred)`.

Back to [[Algorithms]]
