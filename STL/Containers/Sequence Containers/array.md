---
family: "[[Sequence Containers]]"
header: "<array>"
tags:
  - stl
  - array
---
# array

- The `std::array` class is a [sequence container](https://en.cppreference.com/w/cpp/container/array "cpp/container/array") that wraps a fixed-size C array whose length is a compile-time constant, giving it the container interface (iterators, `size()`, `at()`, comparisons) at no runtime cost.
- Implementation: an aggregate struct holding one `T[N]` member. There is no heap allocation and no constructor: the elements live inside the object itself (on the stack for a local), so the size never changes.

Family: [[Sequence Containers]].

## Functions and their Complexity

| Function                                         | Time                                              |
| ------------------------------------------------ | ------------------------------------------------- |
| aggregate initialization                         | O(N)                                              |
| default initialization                           | O(1) for scalars (elements stay uninitialized), O(N) for class types |
| `operator[]`, `at`, `front`, `back`, `data`, `std::get` | O(1)                                       |
| `empty`, `size`                      | O(1) (constant expressions)                       |
| `fill`                                           | O(N)                                              |
| `swap` (member and `std::swap`)                  | O(N) (swaps element by element)                   |
| `==` `!=` `<` `<=` `>` `>=`      | O(N), lexicographic                               |

## Iterator and Reference Invalidation

There is no insert, erase or resize, so the only operation that touches iterators is `swap`.

| Operation          | Iterators                                              | References and pointers                          | Condition |
| ------------------ | ------------------------------------------------------ | ------------------------------------------------ | --------- |
| `fill`, assignment | stay valid                                             | stay valid                                       | always    |
| `swap`             | stay valid and keep pointing at the same positions, which now hold the other array's values | same as iterators | always |

## Header

```cpp
#include <array>
#include <cassert>    // assert, used by the demos only
#include <stdexcept>  // std::out_of_range
#include <utility>    // std::move, std::swap
```

## 1. Initialization and Declaration

`array` has no user-declared constructors, so initialization is aggregate initialization.

```cpp
void initialization()
{
    std::array<int, 3> a1{1, 2, 3};
    std::array<int, 3> a2{};                   // all elements zero
    std::array<int, 3> a3{1};                  // missing elements are value-initialized: {1, 0, 0}
    assert(a1[2] == 3 && a2[0] == 0 && a3[1] == 0);
    // std::array<int, 3> a4;                  // local default init leaves the elements indeterminate: reading them is UB

    std::array<int, 3> a5 = a1;                // copy, O(N)
    std::array<int, 3> a6(std::move(a5));      // moves element by element; for int it is a copy, a5 keeps its values
    assert(a6 == a1);
    auto [x, y, z] = a1;                       // structured binding copies the three elements
    assert(x == 1 && y == 2 && z == 3);

    std::array<int, 0> zero{};                 // a zero-length array is allowed
    assert(zero.empty());
    // C++20: std::to_array({1, 2, 3}) deduces the element type and the size from a braced list
}
```

## 2. Element access

```cpp
void element_access()
{
    std::array<int, 3> a{10, 20, 30};

    assert(a.size() > 0);                      // precondition: front() and back() on array<T, 0> are UB
    assert(a[0] == 10 && a.front() == 10 && a.back() == 30);

    a[1] = 25;                                 // operator[] is unchecked: a[3] here would be UB
    assert(a.at(1) == 25);

    bool threw = false;
    try { (void)a.at(3); }                     // at() is bounds-checked and throws std::out_of_range
    catch (const std::out_of_range&) { threw = true; }
    assert(threw);

    assert(std::get<2>(a) == 30);              // index checked at compile time: std::get<3>(a) does not compile

    int* p = a.data();                         // contiguous storage: usable as a C array
    assert(p == &a[0] && p[2] == 30);
}
```

## 3. Capacity

```cpp
void capacity()
{
    constexpr std::array<int, 3> ca{1, 2, 3};
    static_assert(ca.size() == 3, "size is a constant expression");
    static_assert(ca[1] == 2, "operator[] is constexpr");

    std::array<int, 0> zero{};
    assert(zero.empty() && zero.size() == 0);
    assert(zero.size() - 1 > 1000000);         // size_type is unsigned: size() - 1 wraps around, not -1
    assert(!ca.empty());                       // empty() is true only when N == 0
    // No capacity(), reserve() or resize(): the size never changes.
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::array<int, 3> a{1, 2, 3};
    a.fill(9);                                 // assigns the value to every element
    assert((a == std::array<int, 3>{9, 9, 9}));

    std::array<int, 3> x{1, 2, 3}, y{4, 5, 6};
    int* px = &x[0];
    x.swap(y);                                 // O(N): swaps element by element, nothing is relinked
    assert(x[0] == 4 && y[0] == 1);
    assert(px == &x[0] && *px == 4);           // references and pointers keep their position, only the values changed

    std::array<std::array<int, 2>, 2> grid{};  // nested aggregate: braces for the outer, then the inner arrays
    grid[1][0] = 7;
    assert(grid[1][0] == 7 && grid[0][0] == 0);
    // No push_back, insert, erase or clear: the element count is fixed.
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::array<int, 2> x{1, 2}, y{1, 3};
    assert(x != y && x < y && y > x && !(x == y));  // both arrays must have the same N; lexicographic

    std::swap(x, y);                           // O(N): swaps element by element
    assert(x[1] == 3 && y[1] == 2);

    assert(std::get<0>(x) == 1);               // compile-time index, bounds checked at compile time
}
```

## Applications

- [[Ransom Note]]: a `std::array<int, 26>` zero-initialized with `{}` is the letter counter, indexed by `c - 'a'`. Braces fill only zeros: `{2}` would set just the first element.
- [[Isomorphic Strings]]: two `std::array<int, 128>` store the 1-based position of the previous occurrence of each ASCII character, so `0` means "never seen". A `{}` array starts at 0 and the NUL character is still safe.
- [[Word Pattern]]: `std::array<int, 26>` of last positions for the pattern letters, indexed by `c - 'a'`, so `0` safely means "never seen".
