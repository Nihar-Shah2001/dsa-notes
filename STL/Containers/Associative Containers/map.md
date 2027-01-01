---
family: "[[Associative Containers]]"
header: "<map>"
tags:
  - stl
  - map
---
	# map

- The `std::map` class is an [associative container](https://en.cppreference.com/w/cpp/container/map "cpp/container/map") that stores unique keys, each with a mapped value, sorted by key. Search, insertion and removal are O(log n), and iteration visits the keys in ascending order.
- Implementation: a self-balancing binary search tree (red-black) whose nodes hold a `std::pair<const Key, T>`. Nodes never move, so iterators and references survive inserts and erases of other elements. The key is `const` so it cannot be changed in place.

Family: [[Associative Containers]]. For duplicate keys see multimap.

## Functions and their Complexity

| Function                                         | Time                                                                        |
| ------------------------------------------------ | --------------------------------------------------------------------------- |
| default constructor, comparator constructor      | O(1)                                                                        |
| range, `initializer_list` constructors           | O(n log n) (O(n) if the input is already sorted)                            |
| move constructor                                 | O(1)                                                                        |
| `operator[]`, `at`                               | O(log n) (`operator[]` inserts a default value when the key is missing)     |
| `begin`, `end`, `rbegin`, `rend`                 | O(1)                                                                        |
| `empty`, `size`                      | O(1)                                                                        |
| `find`, `count`, `contains` (C++20)              | O(log n)                                                                    |
| `lower_bound`, `upper_bound`, `equal_range`      | O(log n)                                                                    |
| `insert`, `emplace`, `try_emplace`, `insert_or_assign` (one element) | O(log n) (one root-to-leaf descent, then rebalancing)   |
| `insert` (range of k elements)                   | O(k log(n + k))                                                             |
| `erase(key)`                                     | O(log n + k), k is the number erased (0 or 1 for `map`)                     |
| `erase(iterator)`                                | O(1) amortized                                                              |
| `erase(first, last)`                             | O(log n + k), k is the number erased                                        |
| `clear`                                          | O(n)                                                                        |
| `swap` (member and `std::swap`)                  | O(1)                                                                        |

## Iterator and Reference Invalidation

| Operation                         | Iterators                                             | References and pointers                          | Condition |
| --------------------------------- | ----------------------------------------------------- | ------------------------------------------------ | --------- |
| `insert`, `emplace`, `try_emplace`, `insert_or_assign`, `operator[]` | none                 | none                                             | always    |
| `erase`                           | only the erased elements                              | only the erased elements                         | always    |
| `clear`                           | all                                                   | all                                              | always    |
| `swap`                            | stay valid but belong to the other map (`end()` does not) | stay valid, point into the other map         | always    |

## Header

```cpp
#include <map>
#include <cassert>    // assert, used by the demos only
#include <string>     // key type in the demos
#include <vector>     // source of the range constructor
#include <functional> // std::greater
#include <iterator>   // std::prev
#include <stdexcept>  // std::out_of_range
#include <utility>    // std::pair, std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::map<std::string, int> m1;
    assert(m1.empty());

    std::map<std::string, int> m2{{"b", 2}, {"a", 1}, {"a", 9}};  // sorted by key; for a repeated key the first one wins
    assert(m2.size() == 2 && m2.at("a") == 1);

    std::vector<std::pair<std::string, int>> v{{"x", 1}, {"y", 2}};
    std::map<std::string, int> m3(v.begin(), v.end());            // iterator range of pairs
    assert(m3.size() == 2);

    std::map<int, int, std::greater<int>> m4{{1, 10}, {2, 20}};  // comparator type is part of the type: descending keys
    assert(m4.begin()->first == 2);
    // The comparator must be a strict weak ordering: using <= instead of < is undefined behavior.

    std::map<std::string, int> m5(m2);         // copy
    std::map<std::string, int> m6(std::move(m5));  // m5 is moved-from: valid but unspecified, reassign before reuse
    m5 = std::map<std::string, int>();
    assert(m5.empty() && m6 == m2);
}
```

## 2. Element access

```cpp
void element_access()
{
    std::map<std::string, int> m{{"a", 1}, {"b", 2}};

    assert(m["a"] == 1);                       // operator[] returns T&; T must be default constructible
    m["c"] = 3;                                // a missing key is inserted with a default value, then assigned
    assert(m.size() == 3);
    assert(m["zzz"] == 0 && m.size() == 4);    // even a read through operator[] inserts the key: use find() or contains() to test

    assert(m.at("b") == 2);                    // at() never inserts
    bool threw = false;
    try { (void)m.at("missing"); }             // at() throws std::out_of_range for a missing key
    catch (const std::out_of_range&) { threw = true; }
    assert(threw && m.size() == 4);

    assert(!m.empty());                        // precondition: dereferencing begin() == end() on an empty map is UB
    assert(m.begin()->first == "a" && m.rbegin()->first == "zzz");  // smallest and largest key, O(1)

    m.begin()->second = 10;                    // the mapped value is editable
    // m.begin()->first = "q";                 // does not compile: the key is const

    int sum = 0;
    for (const auto& [key, value] : m) sum += value;  // C++17 structured bindings, keys in ascending order
    assert(sum == 10 + 2 + 3 + 0);

}
```

## 3. Capacity

```cpp
void capacity()
{
    std::map<std::string, int> m{{"a", 1}, {"b", 2}};
    assert(!m.empty());
    assert(m.size() == 2);

    std::map<std::string, int> e;
    assert(e.empty() && e.size() == 0);        // an empty map is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
    // There is no capacity() or reserve().
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::map<std::string, int> m;
    auto r1 = m.insert({"a", 1});              // returns pair<iterator, bool>
    assert(r1.second && r1.first->second == 1);
    auto r2 = m.insert({"a", 99});             // key exists: nothing is overwritten, bool is false
    assert(!r2.second && m.at("a") == 1);

    auto r3 = m.insert_or_assign("a", 2);      // C++17: overwrites an existing value, bool is false when the key existed
    assert(!r3.second && m.at("a") == 2);
    auto r4 = m.insert_or_assign("b", 3);
    assert(r4.second && m.at("b") == 3);

    auto r5 = m.try_emplace("c", 4);           // C++17: constructs the value only if the key is absent
    assert(r5.second && m.at("c") == 4);
    auto r6 = m.try_emplace("c", 5);           // key exists: the arguments are not consumed, nothing changes
    assert(!r6.second && m.at("c") == 4);

    auto r7 = m.emplace("d", 6);               // constructs the pair in place, returns pair<iterator, bool>
    assert(r7.second);
    m.insert({{"f", 8}, {"g", 9}});            // initializer_list
    assert(m.size() == 6);

    assert(m.erase("g") == 1);                 // erase(key) returns how many were removed
    assert(m.erase("zz") == 0);                // a missing key is fine
    auto it = m.erase(m.find("f"));            // erase(iterator) returns the iterator after the erased one
    assert(it == m.end());
    // m.erase(m.end()) and m.erase(m.find(x)) with x absent are UB: erase(end()) is invalid
    m.erase(m.begin(), m.find("c"));           // range erase [first, last)
    assert(m.size() == 2 && m.begin()->first == "c");

    m.emplace("e", 7);
    for (auto cur = m.begin(); cur != m.end();) {   // erase while iterating: always reassign from erase()
        if (cur->second % 2 == 0) cur = m.erase(cur);
        else ++cur;
    }
    assert(m.size() == 1 && m.begin()->first == "e");

    auto keep = m.find("e");
    m.insert({"a", 1});
    m.insert({"zz", 2});
    assert(keep->second == 7);                 // insert never invalidates iterators
    m.erase("a");
    m.erase("zz");

    std::map<std::string, int> a{{"p", 1}}, b{{"q", 2}, {"r", 3}};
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
    std::map<int, int> x{{1, 1}, {2, 2}}, y{{9, 9}};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.begin()->first == 9 && y.size() == 2);
}
```

## 6. Lookup

Member lookups use the tree, so they are O(log n). `std::lower_bound` on a map's iterators is O(n), because the iterators are not random access: always call the member.

```cpp
void lookup()
{
    std::map<int, int> m{{10, 1}, {20, 2}, {30, 3}};

    auto it = m.find(20);
    assert(it != m.end() && it->second == 2);
    assert(m.find(25) == m.end());             // a missing key returns end(): compare before dereferencing

    assert(m.count(20) == 1 && m.count(25) == 0);  // for a map count is 0 or 1
    // C++20: m.contains(20)

    assert(m.lower_bound(25)->first == 30);    // first key not less than 25
    assert(m.upper_bound(20)->first == 30);    // first key greater than 20
    assert(m.lower_bound(31) == m.end());      // nothing is >= 31: dereferencing end() is UB

    auto range = m.equal_range(20);            // pair [lower_bound, upper_bound)
    assert(range.first->first == 20 && range.second->first == 30);

    auto above = m.upper_bound(25);            // first key > 25; the floor (largest key <= 25) is the one before it, if above != begin()
    assert(above != m.begin() && std::prev(above)->first == 20);
}
```

## Applications
