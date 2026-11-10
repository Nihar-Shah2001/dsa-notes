---
type: hub
topic: stl
tags:
  - stl
  - hub
  - competitive-programming
---
# Competitive Coding Tips

Reference for DSA interviews and contests (Codeforces, AtCoder, CSES, LeetCode). Container-specific notes stay in their own pages; this page holds what cuts across them.

## Complexity targets

About 10^8 simple operations per second, so pick the algorithm from the constraint on `n`.

| Constraint on n | Target complexity           |
| --------------- | --------------------------- |
| n <= 10         | O(n!) or O(n * 2^n)         |
| n <= 20         | O(2^n) or O(n * 2^n)        |
| n <= 500        | O(n^3)                      |
| n <= 5000       | O(n^2)                      |
| n <= 10^5       | O(n log n)                  |
| n <= 10^6       | O(n) or O(n log n)          |
| n >= 10^7       | O(n) with a small constant, or O(log n) |

## Header

```cpp
#include <bits/stdc++.h>  // GCC only: contests accept it, interviews usually do not
#include <cassert>
```

Use explicit headers in interviews and in the notes. `bits/stdc++.h` is a contest shortcut.

## Fast I/O

`cin` and `cout` are slow by default because they stay synchronized with C's `stdio`. Switch that off once, at the top of `main`:

```cpp
int main()
{
    std::ios::sync_with_stdio(false);          // stop syncing with C stdio: cin/cout get much faster
    std::cin.tie(nullptr);                     // do not flush cout before every cin read

    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;

    long long sum = 0;
    for (long long x : a) sum += x;
    std::cout << sum << '\n';                  // '\n' does not flush, std::endl does
}
```

Rules that go with it:

- After `sync_with_stdio(false)`, never mix `cin`/`cout` with `scanf`/`printf` in the same program.
- Print `'\n'`, not `std::endl`. `endl` flushes the buffer every time, which can cost seconds over 10^5 lines.
- Interactive problems are the exception: flush after every query (`std::cout << std::flush` or `endl`), and do not turn the tie off.
- Reading a line after a number: `cin >> n;` leaves the newline in the buffer, so call `std::cin.ignore()` (or `std::getline(std::cin >> std::ws, s)`) before `getline`.
- Build the whole output in a `std::string` or `std::ostringstream` and print it once when there are very many lines.

## Pitfalls

```cpp
void pitfalls()
{
    std::vector<int> empty;
    assert(empty.size() - 1 > 1000000);        // size() is unsigned: size() - 1 wraps around, not -1. Cast: (int)v.size() - 1

    int n = 100000;
    // long long wrong = n * (n + 1) / 2;      // int * int overflows (UB) before the widening: do not write this
    long long right = 1LL * n * (n + 1) / 2;   // widen one operand first
    assert(right == 5000050000LL);

    std::map<int, int> m;
    assert(m[7] == 0 && m.size() == 1);        // operator[] inserts the key on a read: use find()/count() to test

    std::vector<bool> flags(3, true);          // bit-packed: operator[] returns a proxy, not bool&
    auto proxy = flags[0];
    flags[0] = false;
    assert(!proxy);                            // the proxy still refers to the element, it is not a copy: use vector<char> or bitset

    std::priority_queue<int> maxheap;          // default is a max-heap
    std::priority_queue<int, std::vector<int>, std::greater<int>> minheap;
    maxheap.push(3); maxheap.push(1);
    minheap.push(3); minheap.push(1);
    assert(maxheap.top() == 3 && minheap.top() == 1);

    std::vector<int> v{1, 2, 3, 4, 5, 6};
    for (auto it = v.begin(); it != v.end();) {   // erase in a loop: use the returned iterator
        if (*it % 2 == 0) it = v.erase(it);
        else ++it;
    }
    assert((v == std::vector<int>{1, 3, 5}));
}
```

| Pitfall                                         | Cost or failure                                  | Fix                                                        |
| ----------------------------------------------- | ------------------------------------------------ | ---------------------------------------------------------- |
| `vector::erase` or `insert` in the middle inside a loop | O(n) each, so O(n^2) overall            | write into a second vector, or use the erase-remove idiom  |
| `s = s + x` or `s.substr(...)` in a loop        | each call copies the string, O(n^2) overall      | `s += x`, or `string_view` for slices                      |
| Passing `vector` or `string` by value           | O(n) copy per call                               | pass `const std::vector<int>&`                             |
| `vector<vector<int>>` built with `push_back` for a known size | repeated reallocation              | `std::vector<std::vector<int>> g(n, std::vector<int>(m))`  |
| `std::sort` comparator using `<=`               | undefined behavior, can crash                    | strict `<`; the comparator must be a strict weak ordering  |
| `std::lower_bound` on a `set` or `map`          | O(n), because the iterators are not random access | call the member `s.lower_bound(x)`                        |
| `unordered_map` / `unordered_set` with integer keys on Codeforces | crafted keys make every operation O(n) | custom randomized hash, see the unordered notes; or `map`  |
| Many inserts into a hash table or `vector` without `reserve` | repeated rehash or reallocation       | `reserve(n)` once when the final size is known             |
| Using `INT_MAX` as infinity and adding to it    | signed overflow                                  | `INF = 1e9` for `int`, `4e18` for `long long`, add carefully |
| Reading past the end in a `while (cin >> x)` mixed with `getline` | skipped or duplicated lines      | one reading style per input                                |

## Template

```cpp
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) {
        // solve
    }
}
```
