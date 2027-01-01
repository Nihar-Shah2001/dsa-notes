---
family: "[[Sequence Containers]]"
header: "<vector>"
tags:
  - stl
  - vector
---
# vector

- The `std::vector` class is a [sequence container](https://en.cppreference.com/w/cpp/container/vector "cpp/container/vector") that stores its elements contiguously and grows dynamically, so it has O(1) random access and cheap appends at the back.
- Implementation: one heap buffer plus `size` and `capacity`. When `push_back` finds the buffer full, it allocates a larger buffer (about twice the size), moves every element over and frees the old one.

Family: [[Sequence Containers]].

## Functions and their Complexity

| Function                                                       | Time                                                                                                                                      |
| -------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------- |
| default constructor                                            | O(1)                                                                                                                                      |
| count, count and value, range, `initializer_list` constructors | O(n)                                                                                                                                      |
| copy constructor                                               | O(n)                                                                                                                                      |
| move constructor                                               | O(1)                                                                                                                                      |
| `operator[]`, `at`, `front`, `back`, `data`                    | O(1)                                                                                                                                      |
| `empty`, `size`, `capacity`                                    | O(1)                                                                                                                                      |
| `reserve`                                                      | O(n) (only when they reallocate)                                                                                                          |
| `push_back`, `emplace_back`                                    | O(1) amortized (a full buffer is copied into one about twice as big, so the O(n) copy is spread over n pushes; worst single call is O(n)) |
| `pop_back`                                                     | O(1)                                                                                                                                      |
| `insert`, `emplace`                                            | O(n) (shifts the tail; O(1) amortized at the end)                                                                                         |
| `erase`                                                        | O(n) (shifts the tail; O(1) for the last element)                                                                                         |
| `resize`, `clear`                                              | O(n)                                                                                                                                      |
| `swap` (member and `std::swap`)                                | O(1)                                                                                                                                      |
| `==` `!=` `<` `<=` `>` `>=`                                    | O(n), lexicographic                                                                                                                       |
| `std::erase`, `std::erase_if` (C++20)                          | O(n)                                                                                                                                      |

## Iterator and Reference Invalidation

| Operation                  | Iterators                                              | References and pointers                | Condition                              |
| -------------------------- | ------------------------------------------------------ | -------------------------------------- | -------------------------------------- |
| `push_back`, `emplace_back` | all invalid if it reallocates, otherwise only `end()` | same as iterators                      | reallocation when `size() == capacity()` |
| `insert`, `emplace`        | all invalid if it reallocates, otherwise at and after the position | same as iterators          | reallocation when the new size exceeds `capacity()` |
| `erase`, `pop_back`        | at and after the erased position                       | same as iterators                      | always                                 |
| `clear`                    | all                                                    | all                                    | always                                 |
| `reserve`, `resize` growing | all if it reallocates                | all if it reallocates                  | new capacity differs from the old one  |
| `swap`                     | stay valid but now belong to the other vector (`end()` does not) | stay valid, now point into the other vector | always                      |

## Header

```cpp
#include <vector>
#include <cassert>    // assert, used by the demos only
#include <algorithm>  // std::remove_if
#include <iterator>   // std::begin, std::end
#include <stdexcept>  // std::out_of_range
#include <utility>    // std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::vector<int> v1;
    assert(v1.empty());

    std::vector<int> v2(3);                    // 3 value-initialized elements: {0, 0, 0}
    std::vector<int> v3(3, 7);                 // count, value: {7, 7, 7}
    std::vector<int> v4{3, 7};                 // braces pick the initializer_list: {3, 7}, not three 7s
    assert(v2.size() == 3 && v3.size() == 3 && v4.size() == 2);

    int raw[] = {1, 2, 3, 4};
    std::vector<int> v5(std::begin(raw), std::end(raw));  // iterator range [first, last)
    std::vector<int> v6{1, 2, 3};
    assert(v5.size() == 4 && v6.back() == 3);

    std::vector<int> v7(v6);                   // copy
    std::vector<int> v8(std::move(v7));        // v7 is moved-from: valid but unspecified, reassign before reuse
    v7 = std::vector<int>();
    assert(v7.empty() && v8 == v6);
}
```

## 2. Element access

```cpp
void element_access()
{
    std::vector<int> v{10, 20, 30};

    assert(!v.empty());                        // precondition: front(), back() and operator[] on an empty vector are UB
    assert(v[0] == 10 && v.front() == 10 && v.back() == 30);

    v[1] = 25;                                 // operator[] is unchecked: v[3] here would be UB
    assert(v.at(1) == 25);

    bool threw = false;
    try { (void)v.at(3); }                     // at() is bounds-checked and throws std::out_of_range
    catch (const std::out_of_range&) { threw = true; }
    assert(threw);

    int* p = v.data();                         // contiguous storage: usable as a C array
    assert(p == &v[0] && p[2] == 30);
    // For an empty vector data() may or may not be nullptr: do not dereference it.
    // std::vector<bool> is bit-packed: v[i] returns a proxy, not bool&, and data() does not exist.
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::vector<int> v;
    assert(v.empty() && v.size() == 0);
    assert(v.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1

    v.reserve(100);                            // allocates only, never changes size()
    assert(v.capacity() >= 100 && v.size() == 0);
    // v.reserve(n) throws std::length_error when n exceeds the maximum size

    for (int i = 0; i < 5; ++i) v.push_back(i);
    assert(v.size() == 5);

    assert(v.capacity() >= v.size());          // capacity() is the room before the next reallocation

    std::vector<int> big;
    big.reserve(1000);                         // before a bulk insert, reserve the final size: push_back then never reallocates
    big.push_back(0);
    const int* first = big.data();
    for (int i = 1; i < 1000; ++i) big.push_back(i);
    assert(big.data() == first);               // same buffer, so pointers and iterators stayed valid and no element was copied
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::vector<int> v{10, 20, 30};
    v.push_back(40);                           // may reallocate: invalidates all iterators, references, pointers
    int x = 50;
    v.push_back(x);                            // lvalue overload (copy)
    v.push_back(60);                           // rvalue overload (move)
    v.emplace_back(70);
    assert((v == std::vector<int>{10, 20, 30, 40, 50, 60, 70}));
    // v.push_back(v[0]) is allowed even when it reallocates: the library handles the aliasing

    assert(!v.empty());                        // precondition: pop_back() on an empty vector is UB
    v.pop_back();                              // returns void
    assert(v.back() == 60);

    auto it = v.insert(v.begin() + 1, 15);     // returns an iterator to the inserted element
    assert(*it == 15 && v.size() == 7);
    v.insert(v.end(), 2, 99);                  // count copies of a value at the end
    v.emplace(v.begin(), 5);
    assert((v == std::vector<int>{5, 10, 15, 20, 30, 40, 50, 60, 99, 99}));

    it = v.erase(v.begin());                   // returns an iterator to the element after the erased one
    assert(*it == 10);
    v.erase(v.begin() + 7, v.end());           // range erase [first, last); erase(end()) is UB, erase(end(), end()) is fine
    assert((v == std::vector<int>{10, 15, 20, 30, 40, 50, 60}));

    v.erase(std::remove_if(v.begin(), v.end(), [](int n) { return n % 20 == 0; }), v.end());  // erase-remove idiom, C++20: std::erase_if
    assert((v == std::vector<int>{10, 15, 30, 50}));

    v.resize(6);                               // growing value-initializes the new elements
    assert((v == std::vector<int>{10, 15, 30, 50, 0, 0}));
    v.resize(2);                               // shrinking destroys the tail
    assert((v == std::vector<int>{10, 15}));

    v.assign(3, 8);                            // replaces the whole contents
    assert((v == std::vector<int>{8, 8, 8}));

    std::vector<int>::size_type cap = v.capacity();
    v.clear();                                 // size becomes 0, capacity is unchanged
    assert(v.empty() && v.capacity() == cap);

    std::vector<int> w{1, 2, 3};
    w.reserve(10);
    int* p = &w[0];
    w.push_back(4);                            // size < capacity: no reallocation, p stays valid
    assert(p == &w[0]);
    // Pushing past capacity() would reallocate and leave p dangling.

    std::vector<int> a{1, 2}, b{9};
    a.swap(b);                                 // swaps the buffers, no element is moved
    assert(a.size() == 1 && a.front() == 9 && b.size() == 2);
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::vector<int> x{1, 2}, y{1, 3};
    assert(x != y && x < y && y > x && !(x == y));  // lexicographic: the same order that sorts a vector<vector<int>>

    std::swap(x, y);                           // O(1): swaps the buffers, handy for rolling DP rows
    assert(x.back() == 3 && y.back() == 2);
    // C++20: std::erase(v, value) and std::erase_if(v, pred) replace the erase-remove idiom
}
```

## Applications

- [[Merge from the Back]]: `nums1` is a `vector` whose real data is `nums1[0..m)`, so the merge uses `m` and not `size()`, and writes into the spare tail in place.
- [[Read-Write Pointers]]: a write index overwrites the vector in place, and `size()` is stored once as an `int` to avoid the unsigned comparison.
- [[Swap from Both Ends]]: in-place partition of a vector. `nums.size() - 1` on an empty vector wraps around, so the loop uses an `int` end index.
- [[Evaluate Reverse Polish Notation]]: a `vector<int>` used as the stack with `back()` and `pop_back()`, sized once with `reserve`.
- [[Two Sum]]: the result is returned as a braced `{index, index}` `vector<int>`, and the size is cast to `int` once so the loop compares signed with signed.
- [[Plus One]]: updates the digit vector in place from the back; all nines is fixed with `digits[0] = 1` and `push_back(0)`, which is amortized `O(1)`, where `insert(begin(), 1)` would shift all elements.
