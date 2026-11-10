---
family: "[[Sequence Containers]]"
header: "<deque>"
tags:
  - stl
  - deque
---
# deque

- The `std::deque` (double-ended queue) class is a [sequence container](https://en.cppreference.com/w/cpp/container/deque "cpp/container/deque") with O(1) random access and O(1) insertion and removal at both the front and the back.
- Implementation: a table of pointers to fixed-size blocks. Growing at either end adds a block and, when the table is full, reallocates only the table of pointers, so elements are never moved. Storage is not contiguous overall.

Family: [[Sequence Containers]]. 

## Functions and their Complexity

| Function                                         | Time                                                                    |
| ------------------------------------------------ | ----------------------------------------------------------------------- |
| default constructor                              | O(1)                                                                    |
| count, count and value, range, `initializer_list` constructors | O(n)                                                      |
| copy constructor                                 | O(n)                                                                    |
| move constructor                                 | O(1)                                                                    |
| `operator[]`, `at`, `front`, `back`              | O(1) (two pointer hops, slower than `vector`)                           |
| `empty`, `size`                      | O(1)                                                                    |
| `push_back`, `push_front`, `emplace_back`, `emplace_front` | O(1) (only the table of block pointers is reallocated, never the elements) |
| `pop_back`, `pop_front`                          | O(1)                                                                    |
| `insert`, `emplace`                              | O(n) (linear in the distance to the nearer end)                         |
| `erase`                                          | O(n) (linear in the distance to the nearer end)                         |
| `resize`, `clear`                                | O(n)                                                                    |
| `swap` (member and `std::swap`)                  | O(1)                                                                    |

## Iterator and Reference Invalidation

| Operation                                   | Iterators                                  | References and pointers            | Condition                        |
| ------------------------------------------- | ------------------------------------------ | ---------------------------------- | -------------------------------- |
| `push_back`, `push_front`, `emplace_back`, `emplace_front` | all invalid                 | stay valid                         | always                           |
| `insert`, `emplace` in the middle           | all invalid                                | all invalid                        | always                           |
| `insert` at either end                      | all invalid                                | stay valid                         | always                           |
| `erase` in the middle                       | all invalid                                | all invalid                        | always                           |
| `erase`, `pop_back`, `pop_front` at an end  | only the erased element (and `end()` at the back) | only the erased element     | always                           |
| `clear`                                     | all                                        | all                                | always                           |
| `swap`                                      | stay valid but belong to the other deque (`end()` does not) | stay valid, point into the other deque | always            |

## Header

```cpp
#include <deque>
#include <cassert>    // assert, used by the demos only
#include <vector>     // source of the range constructor
#include <stdexcept>  // std::out_of_range
#include <utility>    // std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::deque<int> d1;
    assert(d1.empty());

    std::deque<int> d2(3);                     // 3 value-initialized elements: {0, 0, 0}
    std::deque<int> d3(3, 7);                  // count, value: {7, 7, 7}
    std::deque<int> d4{3, 7};                  // braces pick the initializer_list: {3, 7}, not three 7s
    assert(d2.size() == 3 && d3.size() == 3 && d4.size() == 2);

    std::vector<int> src{1, 2, 3, 4};
    std::deque<int> d5(src.begin(), src.end());  // iterator range [first, last)
    std::deque<int> d6{1, 2, 3};
    assert(d5.size() == 4 && d6.back() == 3);

    std::deque<int> d7(d6);                    // copy
    std::deque<int> d8(std::move(d7));         // d7 is moved-from: valid but unspecified, reassign before reuse
    d7 = std::deque<int>();
    assert(d7.empty() && d8 == d6);
}
```

## 2. Element access

```cpp
void element_access()
{
    std::deque<int> d{10, 20, 30};

    assert(!d.empty());                        // precondition: front(), back() and operator[] on an empty deque are UB
    assert(d[0] == 10 && d.front() == 10 && d.back() == 30);

    d[1] = 25;                                 // operator[] is unchecked: d[3] here would be UB
    assert(d.at(1) == 25);

    bool threw = false;
    try { (void)d.at(3); }                     // at() is bounds-checked and throws std::out_of_range
    catch (const std::out_of_range&) { threw = true; }
    assert(threw);
    // There is no data(): storage is not contiguous, so &d[0] + i is not d[i].
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::deque<int> d;
    assert(d.empty() && d.size() == 0);
    assert(d.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1

    for (int i = 0; i < 5; ++i) d.push_back(i);
    assert(d.size() == 5 && !d.empty());

    assert(d.size() == 5);                     // there is no capacity() or reserve()
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::deque<int> d{10, 20, 30};
    d.push_back(40);
    d.push_front(5);
    int x = 50;
    d.push_back(x);                            // lvalue overload (copy)
    d.push_back(60);                           // rvalue overload (move)
    d.emplace_back(70);
    d.emplace_front(1);
    assert((d == std::deque<int>{1, 5, 10, 20, 30, 40, 50, 60, 70}));

    assert(!d.empty());                        // precondition: pop_back() and pop_front() on an empty deque are UB
    d.pop_back();
    d.pop_front();
    assert((d == std::deque<int>{5, 10, 20, 30, 40, 50, 60}));

    auto it = d.insert(d.begin() + 1, 7);      // returns an iterator to the inserted element, O(distance to nearer end)
    assert(*it == 7);
    it = d.erase(d.begin() + 1);               // returns an iterator to the element after the erased one
    assert(*it == 10);
    // d.erase(d.end()) is UB; erase(end(), end()) is fine (empty range)

    d.resize(9);                               // growing value-initializes the new elements
    assert(d.size() == 9 && d.back() == 0);
    d.resize(3);
    assert((d == std::deque<int>{5, 10, 20}));

    d.assign(2, 8);                            // replaces the whole contents
    assert((d == std::deque<int>{8, 8}));

    std::deque<int> r{1, 2, 3};
    int& first = r[1];
    for (int i = 0; i < 1000; ++i) r.push_back(i);  // push at the ends invalidates iterators, not references
    assert(&first == &r[1]);

    std::deque<int> a{1, 2}, b{9};
    a.swap(b);                                 // swaps the internal tables, no element is moved
    assert(a.size() == 1 && a.front() == 9 && b.size() == 2);

    b.clear();                                 // no capacity to keep: just empties it
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::deque<int> x{1, 2}, y{9};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.front() == 9 && y.size() == 2);
}
```

## Applications
