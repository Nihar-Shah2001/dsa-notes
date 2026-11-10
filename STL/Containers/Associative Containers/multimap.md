---
family: "[[Associative Containers]]"
header: "<map>"
tags:
  - stl
  - multimap
---
# multimap

- The `std::multimap` class is an [associative container](https://en.cppreference.com/w/cpp/container/multimap "cpp/container/multimap") that stores key-value pairs sorted by key like map, but allows several elements with the same key. Search, insertion and removal are O(log n).
- Implementation: the same self-balancing binary search tree (red-black) as `map`, with no uniqueness check on insert. Pairs with equal keys sit next to each other in insertion order. There is no `operator[]` or `at`, since one key can map to several values.

Family: [[Associative Containers]]. Header: `<map>` (there is no `<multimap>`).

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
| `swap`                            | stay valid but belong to the other multimap (`end()` does not) | stay valid, point into the other multimap | always |

## Header

```cpp
#include <map>
#include <cassert>    // assert, used by the demos only
#include <string>     // mapped type in the demos
#include <vector>     // source of the range constructor
#include <functional> // std::greater
#include <iterator>   // std::next, std::distance
#include <utility>    // std::pair, std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::multimap<int, std::string> m1;
    assert(m1.empty());

    std::multimap<int, std::string> m2{{2, "b"}, {1, "a"}, {1, "c"}};  // sorted by key, repeated keys kept in insertion order
    assert(m2.size() == 3 && m2.count(1) == 2);
    assert(m2.begin()->second == "a");         // of the two key-1 pairs, "a" was inserted first

    std::vector<std::pair<int, std::string>> v{{5, "x"}, {5, "y"}};
    std::multimap<int, std::string> m3(v.begin(), v.end());  // iterator range of pairs
    assert(m3.size() == 2);

    std::multimap<int, std::string, std::greater<int>> m4{{1, "a"}, {2, "b"}};  // comparator type is part of the type: descending keys
    assert(m4.begin()->first == 2);
    // The comparator must be a strict weak ordering: using <= instead of < is undefined behavior.

    std::multimap<int, std::string> m5(m2);    // copy
    std::multimap<int, std::string> m6(std::move(m5));  // m5 is moved-from: valid but unspecified, reassign before reuse
    m5 = std::multimap<int, std::string>();
    assert(m5.empty() && m6 == m2);
}
```

## 2. Element access

A `multimap` has no `operator[]` or `at`: one key can have several values, so there is no single value to return. You reach elements through iterators; lookup by key is in section 6.

```cpp
void element_access()
{
    std::multimap<int, std::string> m{{1, "a"}, {1, "b"}, {2, "c"}};

    assert(!m.empty());                        // precondition: dereferencing begin() == end() on an empty multimap is UB
    assert(m.begin()->first == 1 && m.rbegin()->first == 2);  // smallest and largest key, O(1)
    assert(std::next(m.begin())->second == "b");

    m.begin()->second = "z";                   // the mapped value is editable
    // m.begin()->first = 5;                   // does not compile: the key is const
    assert(m.begin()->second == "z");

    int count = 0;
    for (const auto& [key, value] : m) count += key;  // C++17 structured bindings, keys in ascending order
    assert(count == 1 + 1 + 2);

}
```

## 3. Capacity

```cpp
void capacity()
{
    std::multimap<int, std::string> m{{1, "a"}, {1, "b"}};
    assert(!m.empty());
    assert(m.size() == 2);                     // size counts every pair, duplicates included

    std::multimap<int, std::string> e;
    assert(e.empty() && e.size() == 0);        // an empty multimap is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
    // There is no capacity() or reserve().
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::multimap<int, std::string> m;
    auto it1 = m.insert({1, "a"});             // always succeeds, returns only an iterator
    auto it2 = m.insert({1, "b"});
    assert(it1 != it2 && m.count(1) == 2);
    assert(std::next(it1) == it2);             // equal keys keep insertion order

    m.insert({{2, "c"}, {3, "d"}});            // initializer_list
    m.emplace(3, "e");                         // constructs the pair in place, returns an iterator
    assert(m.size() == 5);

    assert(m.erase(3) == 2);                   // erase(key) removes every pair with that key and returns the count
    assert(m.erase(999) == 0);                 // a missing key is fine
    m.erase(m.find(1));                        // erase(iterator) removes exactly one pair
    assert(m.count(1) == 1);
    // m.erase(m.end()) and m.erase(m.find(x)) with x absent are UB: erase(end()) is invalid
    m.erase(m.lower_bound(1), m.upper_bound(1));    // range erase [first, last): removes the remaining key-1 pairs
    assert(m.size() == 1 && m.begin()->first == 2);

    m.emplace(4, "f");
    for (auto cur = m.begin(); cur != m.end();) {   // erase while iterating: always reassign from erase()
        if (cur->first == 4) cur = m.erase(cur);
        else ++cur;
    }
    assert(m.size() == 1 && m.begin()->second == "c");

    auto keep = m.begin();
    m.insert({1, "a"});
    m.insert({9, "z"});
    assert(keep->first == 2);                  // insert never invalidates iterators
    m.erase(1);
    m.erase(9);

    std::multimap<int, std::string> a{{1, "p"}}, b{{2, "q"}, {3, "r"}};
    a.swap(b);                                 // swaps the trees and comparators
    assert(a.size() == 2 && b.size() == 1);
    b.clear();
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::multimap<int, int> x{{1, 1}, {1, 2}}, y{{9, 9}};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.begin()->first == 9 && y.size() == 2);
}
```

## 6. Lookup

Member lookups use the tree, so they are O(log n). `equal_range` is the way to visit all values of one key.

```cpp
void lookup()
{
    std::multimap<int, int> m{{1, 10}, {1, 20}, {2, 30}};

    auto it = m.find(1);                       // an iterator to one of the matches (not specified which)
    assert(it != m.end() && it->first == 1);
    assert(m.find(5) == m.end());              // a missing key returns end(): compare before dereferencing

    assert(m.count(1) == 2 && m.count(5) == 0);
    // C++20: m.contains(1)

    auto range = m.equal_range(1);             // pair [lower_bound, upper_bound): all pairs with the key
    int sum = 0;
    for (auto cur = range.first; cur != range.second; ++cur) sum += cur->second;  // values in insertion order
    assert(sum == 30 && std::distance(range.first, range.second) == 2);

    assert(m.lower_bound(1)->second == 10);    // first pair with key >= 1
    assert(m.upper_bound(1)->first == 2);      // first pair with key > 1
    assert(m.lower_bound(3) == m.end());       // nothing is >= 3: dereferencing end() is UB
}
```

## Applications
