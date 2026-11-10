---
family: "[[Associative Containers]]"
header: "<set>"
tags:
  - stl
  - set
---
# set

- The `std::set` class is an [associative container](https://en.cppreference.com/w/cpp/container/set "cpp/container/set") that stores unique keys in sorted order. Search, insertion and removal are O(log n), and the elements are always traversed in ascending order of the comparator.
- Implementation: a self-balancing binary search tree, a red-black tree in every major standard library. Each element sits in its own heap node, so nodes never move: that is why iterators and references survive inserts and erases of other elements.

Family: [[Associative Containers]]. For duplicate keys see multiset.

## Functions and their Complexity

| Function                                         | Time                                                                        |
| ------------------------------------------------ | --------------------------------------------------------------------------- |
| default constructor, comparator constructor      | O(1)                                                                        |
| range, `initializer_list` constructors           | O(n log n) (O(n) if the input is already sorted)                            |
| move constructor                                 | O(1)                                                                        |
| `begin`, `end`, `rbegin`, `rend`                 | O(1)                                                                        |
| `empty`, `size`                      | O(1)                                                                        |
| `find`, `count`, `contains` (C++20)              | O(log n)                                                                    |
| `lower_bound`, `upper_bound`, `equal_range`      | O(log n)                                                                    |
| `insert`, `emplace` (one element)                | O(log n) (one root-to-leaf descent, then rebalancing)                       |
| `insert` (range of k elements)                   | O(k log(n + k))                                                             |
| `erase(key)`                                     | O(log n + k), k is the number erased (0 or 1 for `set`)                     |
| `erase(iterator)`                                | O(1) amortized                                                              |
| `erase(first, last)`                             | O(log n + k), k is the number erased                                        |
| `clear`                                          | O(n)                                                                        |
| `swap` (member and `std::swap`)                  | O(1)                                                                        |

## Iterator and Reference Invalidation

| Operation                         | Iterators                                             | References and pointers                          | Condition |
| --------------------------------- | ----------------------------------------------------- | ------------------------------------------------ | --------- |
| `insert`, `emplace` | none                                                | none                                             | always    |
| `erase`                           | only the erased elements                              | only the erased elements                         | always    |
| `clear`                           | all                                                   | all                                              | always    |
| `swap`                            | stay valid but belong to the other set (`end()` does not) | stay valid, point into the other set         | always    |

## Header

```cpp
#include <set>
#include <cassert>    // assert, used by the demos only
#include <vector>     // source of the range constructor and range insert
#include <functional> // std::greater
#include <iterator>   // std::next, std::prev
#include <cstdlib>    // std::abs, used by the custom comparator
#include <utility>    // std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::set<int> s1;
    assert(s1.empty());

    std::set<int> s2{3, 1, 2, 3};              // sorted, duplicates dropped: {1, 2, 3}
    assert(s2.size() == 3 && *s2.begin() == 1);

    std::vector<int> v{5, 1, 4, 1};
    std::set<int> s3(v.begin(), v.end());      // iterator range: {1, 4, 5}
    assert(s3.size() == 3);

    std::set<int, std::greater<int>> s4{1, 2, 3};  // comparator type is part of the type: descending order
    assert(*s4.begin() == 3);

    auto by_abs = [](int a, int b) { return std::abs(a) < std::abs(b); };
    std::set<int, decltype(by_abs)> s5({-3, 1, 3, -1}, by_abs);  // keys equivalent under the comparator count as duplicates: {1, -3}
    assert(s5.size() == 2 && *s5.begin() == 1 && *s5.rbegin() == -3);
    // The comparator must be a strict weak ordering: using <= instead of < is undefined behavior.

    std::set<int> s6(s2);                      // copy
    std::set<int> s7(std::move(s6));           // s6 is moved-from: valid but unspecified, reassign before reuse
    s6 = std::set<int>();
    assert(s6.empty() && s7 == s2);
}
```

## 2. Element access

A `set` has no `operator[]`, `at` or `front`. You reach elements through iterators; lookup by key is in section 6.

```cpp
void element_access()
{
    std::set<int> s{10, 20, 30};

    assert(!s.empty());                        // precondition: dereferencing begin() == end() on an empty set is UB
    assert(*s.begin() == 10 && *s.rbegin() == 30);  // smallest and largest, O(1)
    assert(*std::next(s.begin()) == 20);       // the i-th element costs O(i): walk the iterators

    // *s.begin() = 5;                         // does not compile: elements are const, changing a key would break the order
    // To change a key: erase it and insert the new one,.
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::set<int> s{10, 20, 30};
    assert(!s.empty());
    assert(s.size() == 3);

    std::set<int> e;
    assert(e.empty() && e.size() == 0);        // an empty set is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
    // There is no capacity() or reserve().
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::set<int> s;
    auto r1 = s.insert(20);                    // returns pair<iterator, bool>
    assert(r1.second && *r1.first == 20);
    auto r2 = s.insert(20);                    // duplicate: nothing changes, bool is false, iterator points to the existing key
    assert(!r2.second && r2.first == r1.first && s.size() == 1);

    s.insert({10, 30, 40});                    // initializer_list
    std::vector<int> v{50, 50, 60};
    s.insert(v.begin(), v.end());              // range insert, duplicates skipped
    assert((s == std::set<int>{10, 20, 30, 40, 50, 60}));

    auto r3 = s.emplace(70);                   // constructs in place, returns pair<iterator, bool>
    assert(r3.second);

    assert(s.erase(70) == 1);                  // erase(key) returns how many were removed
    assert(s.erase(999) == 0);                 // a missing key is fine
    auto it = s.erase(s.find(60));             // erase(iterator) returns the iterator after the erased one
    assert(it == s.end());
    // s.erase(s.end()) and s.erase(s.find(x)) with x absent are UB: erase(end()) is invalid
    s.erase(s.begin(), s.find(30));            // range erase [first, last)
    assert((s == std::set<int>{30, 40, 50}));

    for (auto cur = s.begin(); cur != s.end();) {   // erase while iterating: always reassign from erase()
        if (*cur % 20 == 0) cur = s.erase(cur);
        else ++cur;
    }
    assert((s == std::set<int>{30, 50}));

    auto keep = s.find(30);
    s.insert(1);
    s.insert(200);
    assert(*keep == 30);                       // insert never invalidates iterators
    s.erase(1);
    s.erase(200);

    std::set<int> a{1, 2}, b{9};
    a.swap(b);                                 // swaps the trees and comparators
    assert(a.size() == 1 && *a.begin() == 9 && b.size() == 2);
    b.clear();
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::set<int> x{1, 2}, y{9};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && *x.begin() == 9 && y.size() == 2);
}
```

## 6. Lookup

Member lookups use the tree, so they are O(log n). `std::lower_bound` on a set's iterators is O(n), because the iterators are not random access: always call the member.

```cpp
void lookup()
{
    std::set<int> s{10, 20, 30, 40};

    auto it = s.find(20);
    assert(it != s.end() && *it == 20);
    assert(s.find(25) == s.end());             // a missing key returns end(): compare before dereferencing

    assert(s.count(20) == 1 && s.count(25) == 0);  // for a set count is 0 or 1
    // C++20: s.contains(20)

    assert(*s.lower_bound(20) == 20);          // first element not less than the key
    assert(*s.lower_bound(25) == 30);
    assert(*s.upper_bound(20) == 30);          // first element greater than the key
    assert(s.lower_bound(41) == s.end());      // nothing is >= 41: dereferencing end() is UB

    auto range = s.equal_range(20);            // pair [lower_bound, upper_bound)
    assert(*range.first == 20 && *range.second == 30);

    auto above = s.upper_bound(25);            // first key > 25; the predecessor (largest key <= 25) is the one before it, if above != begin()
    assert(above != s.begin() && *std::prev(above) == 20);
}
```

## Applications
- [[Happy Number]]: the first working version stored the visited values in a `set` and used `insert(x).second` to detect a repeat in one lookup. The saved solution needs no container.
- [[Longest Consecutive Sequence]]: the first version walked neighbours in a `std::set`, which is `O(n log n)`; the saved solution uses `unordered_set` for `O(n)` expected.
