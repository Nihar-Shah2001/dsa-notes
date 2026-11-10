---
family: "[[Associative Containers]]"
header: "<set>"
tags:
  - stl
  - multiset
---
# multiset

- The `std::multiset` class is an [associative container](https://en.cppreference.com/w/cpp/container/multiset "cpp/container/multiset") that stores keys in sorted order like set, but allows several elements with equivalent keys. Search, insertion and removal are O(log n).
- Implementation: the same self-balancing binary search tree (red-black) as `set`, with no uniqueness check on insert. Equivalent elements sit next to each other, and a new one is placed after the existing ones, so insertion order is kept among equals.

Family: [[Associative Containers]]. Header: `<set>` (there is no `<multiset>`).

## Functions and their Complexity

| Function                                         | Time                                                                        |
| ------------------------------------------------ | --------------------------------------------------------------------------- |
| default constructor, comparator constructor      | O(1)                                                                        |
| range, `initializer_list` constructors           | O(n log n) (O(n) if the input is already sorted)                            |
| move constructor                                 | O(1)                                                                        |
| `begin`, `end`, `rbegin`, `rend`                 | O(1)                                                                        |
| `empty`, `size`                      | O(1)                                                                        |
| `find`, `contains` (C++20)                       | O(log n)                                                                    |
| `count`                                          | O(log n + k), k is the number of matches                                    |
| `lower_bound`, `upper_bound`, `equal_range`      | O(log n)                                                                    |
| `insert`, `emplace` (one element)                | O(log n) (one root-to-leaf descent, then rebalancing)                       |
| `insert` (range of k elements)                   | O(k log(n + k))                                                             |
| `erase(key)`                                     | O(log n + k), k is the number erased                                        |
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
| `swap`                            | stay valid but belong to the other multiset (`end()` does not) | stay valid, point into the other multiset | always |

## Header

```cpp
#include <set>
#include <cassert>    // assert, used by the demos only
#include <vector>     // source of the range constructor and range insert
#include <functional> // std::greater
#include <iterator>   // std::next, std::distance
#include <utility>    // std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::multiset<int> s1;
    assert(s1.empty());

    std::multiset<int> s2{3, 1, 2, 3, 3};      // sorted, duplicates kept: {1, 2, 3, 3, 3}
    assert(s2.size() == 5 && s2.count(3) == 3);

    std::vector<int> v{5, 1, 4, 1};
    std::multiset<int> s3(v.begin(), v.end()); // iterator range: {1, 1, 4, 5}
    assert(s3.size() == 4);

    std::multiset<int, std::greater<int>> s4{1, 2, 2, 3};  // comparator type is part of the type: descending order
    assert(*s4.begin() == 3 && s4.size() == 4);
    // The comparator must be a strict weak ordering: using <= instead of < is undefined behavior.

    std::multiset<int> s5(s2);                 // copy
    std::multiset<int> s6(std::move(s5));      // s5 is moved-from: valid but unspecified, reassign before reuse
    s5 = std::multiset<int>();
    assert(s5.empty() && s6 == s2);
}
```

## 2. Element access

A `multiset` has no `operator[]`, `at` or `front`. You reach elements through iterators; lookup by key is in section 6.

```cpp
void element_access()
{
    std::multiset<int> s{10, 20, 20, 30};

    assert(!s.empty());                        // precondition: dereferencing begin() == end() on an empty multiset is UB
    assert(*s.begin() == 10 && *s.rbegin() == 30);  // smallest and largest, O(1)
    assert(*std::next(s.begin(), 2) == 20);    // the i-th element costs O(i): walk the iterators

    // *s.begin() = 5;                         // does not compile: elements are const, changing a key would break the order
    // To change a key: erase one element and insert the new one,.
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::multiset<int> s{10, 20, 20};
    assert(!s.empty());
    assert(s.size() == 3);                     // size counts every duplicate

    std::multiset<int> e;
    assert(e.empty() && e.size() == 0);        // an empty multiset is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
    // There is no capacity() or reserve().
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::multiset<int> s;
    auto it1 = s.insert(20);                   // always succeeds, returns only an iterator
    auto it2 = s.insert(20);
    assert(it1 != it2 && s.count(20) == 2);
    assert(std::next(it1) == it2);             // equal elements keep insertion order

    s.insert({10, 20, 30});                    // initializer_list
    std::vector<int> v{30, 30};
    s.insert(v.begin(), v.end());              // range insert, duplicates kept
    s.emplace(40);                             // constructs in place, returns an iterator
    assert((s == std::multiset<int>{10, 20, 20, 20, 30, 30, 30, 40}));

    assert(s.erase(20) == 3);                  // erase(key) removes every equal element and returns the count
    assert(s.erase(999) == 0);                 // a missing key is fine
    s.erase(s.find(30));                       // erase(iterator) removes exactly one element
    assert(s.count(30) == 2);
    // s.erase(s.end()) and s.erase(s.find(x)) with x absent are UB: erase(end()) is invalid
    s.erase(s.lower_bound(30), s.upper_bound(30));  // range erase [first, last): removes all remaining 30s
    assert((s == std::multiset<int>{10, 40}));

    for (auto cur = s.begin(); cur != s.end();) {   // erase while iterating: always reassign from erase()
        if (*cur >= 40) cur = s.erase(cur);
        else ++cur;
    }
    assert((s == std::multiset<int>{10}));

    auto keep = s.find(10);
    s.insert(1);
    s.insert(200);
    assert(*keep == 10);                       // insert never invalidates iterators
    s.erase(1);
    s.erase(200);

    std::multiset<int> a{1, 2}, b{9, 9, 9};
    a.swap(b);                                 // swaps the trees and comparators
    assert(a.size() == 3 && b.size() == 2);
    b.clear();
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::multiset<int> x{1, 2, 2}, y{9};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && *x.begin() == 9 && y.size() == 3);
}
```

## 6. Lookup

Member lookups use the tree, so they are O(log n). `std::lower_bound` on a multiset's iterators is O(n), because the iterators are not random access: always call the member.

```cpp
void lookup()
{
    std::multiset<int> s{10, 20, 20, 20, 30};

    auto it = s.find(20);                      // an iterator to one of the matches (not specified which)
    assert(it != s.end() && *it == 20);
    assert(s.find(25) == s.end());             // a missing key returns end(): compare before dereferencing

    assert(s.count(20) == 3 && s.count(25) == 0);
    // C++20: s.contains(20)

    auto first = s.lower_bound(20);            // first element not less than the key: the first of the equals
    auto past = s.upper_bound(20);             // first element greater than the key
    assert(*first == 20 && *past == 30);
    assert(std::distance(first, past) == 3);   // the equal range holds all three

    auto range = s.equal_range(20);            // pair [lower_bound, upper_bound)
    assert(range.first == first && range.second == past);
    assert(s.lower_bound(31) == s.end());      // nothing is >= 31: dereferencing end() is UB
}
```

## Applications
