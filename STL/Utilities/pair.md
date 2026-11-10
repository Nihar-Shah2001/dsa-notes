---
family: "[[Utilities]]"
header: "<utility>"
tags:
  - stl
  - pair
---
# pair

- `std::pair<T1, T2>` is a struct that holds exactly two values of possibly different types, in the public members `first` and `second`. Comparison is lexicographic (`first`, then `second`), so pairs sort and work as map keys without extra code. See [cppreference](https://en.cppreference.com/w/cpp/utility/pair).
- Implementation: a plain struct with two data members and no heap allocation. Every operation is a member-wise operation on the two values, so the cost is O(1) plus the cost of copying, moving or comparing `T1` and `T2`.

Family: [[Utilities]]. `map` and `unordered_map` store `pair<const Key, Value>` elements.

## Functions and their Complexity

`pair` is not iterable, so there is no invalidation table. Costs below are on top of the cost of the member operation, for example O(length) for a `string` member.

| Function                                           | Time                                                          |
| -------------------------------------------------- | ------------------------------------------------------------- |
| default, value, copy, converting constructors      | O(1) plus copying the two members                             |
| move constructor                                   | O(1) plus moving the two members                              |
| `first`, `second`                                  | O(1)                                                          |
| `operator=`                                        | O(1) plus copying or moving the two members                   |
| `swap` (member and `std::swap`)                    | O(1) plus swapping the two members                            |
| `std::make_pair`, `std::get`, `std::tie`           | O(1)                                                          |
| `==` `!=` `<` `<=` `>` `>=`                        | O(1) plus comparing members (`first` first, `second` only if `first` is equal) |

## Header

```cpp
#include <utility>    // std::pair, std::make_pair, std::move, std::swap
#include <cassert>    // assert, used by the demos only
#include <algorithm>  // std::sort, std::min, std::max
#include <functional> // std::greater
#include <map>        // map demo
#include <queue>      // priority_queue demo
#include <string>
#include <tuple>      // std::tie
#include <vector>
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::pair<int, std::string> p1;            // value-initialized: {0, ""}
    assert(p1.first == 0 && p1.second.empty());

    std::pair<int, std::string> p2(3, "abc");
    std::pair<int, std::string> p3{4, "x"};
    std::pair<int, int> p4 = {1, 2};
    assert(p2.first == 3 && p3.second == "x" && p4.second == 2);

    auto p5 = std::make_pair(5, 2.5);          // deduces pair<int, double>
    std::pair p6(7, 'c');                      // class template argument deduction (C++17): pair<int, char>
    assert(p5.second == 2.5 && p6.second == 'c');
    // std::make_pair("abc", 1) deduces pair<const char*, int>: write std::string("abc") when you need a string

    std::pair<long long, int> p7(p4);          // converting copy: int -> long long
    std::pair<int, std::string> p8(p2);        // copy
    std::pair<int, std::string> p9(std::move(p2));   // move: p2.second is valid but unspecified
    assert(p7.first == 1 && p8.second == "abc" && p9.second == "abc");
}
```

## 2. Element access

```cpp
void element_access()
{
    std::pair<int, std::string> p(3, "abc");
    assert(p.first == 3 && p.second == "abc"); // public members, no getters
    p.first++;                                 // members are plain lvalues
    p.second += "d";
    assert(p.first == 4 && p.second == "abcd");

    auto [a, b] = p;                           // structured bindings (C++17): copies
    assert(a == 4 && b == "abcd");
    auto& [x, y] = p;                          // binds by reference: writes go through to p
    x = 10;
    assert(p.first == 10);

    assert(std::get<0>(p) == 10 && std::get<1>(p) == "abcd");   // index must be a compile-time constant
    assert(std::get<int>(p) == 10);            // by type: only valid when the two types differ
    std::get<0>(p) = 11;
    assert(p.first == 11 && y == "abcd");
}
```

## 3. Modifiers

```cpp
void modifiers()
{
    std::pair<int, int> p(1, 2), q(3, 4);
    p = {9, 8};                                // assign both members from a braced list
    assert(p.first == 9 && p.second == 8);
    p = std::make_pair(5, 6);
    assert(p.second == 6);

    p.swap(q);                                 // member swap
    assert(p.first == 3 && q.first == 5);
    std::swap(p, q);                           // non-member swap
    assert(p.first == 5 && q.first == 3);
}
```

## 4. Non-member functions

```cpp
void non_member_functions()
{
    std::pair<int, int> a(1, 5), b(2, 0), c(1, 7);
    assert(a < b);                             // first differs: 1 < 2 decides
    assert(a < c);                             // first equal: second decides, 5 < 7
    assert(a == std::make_pair(1, 5) && a != b && b > a && a <= c && c >= a);
    assert(std::min(a, b) == a && std::max(a, c) == c);   // min and max use the same ordering

    int lo = 0, hi = 0;
    std::tie(lo, hi) = a;                      // unpack into existing variables (structured bindings declare new ones)
    assert(lo == 1 && hi == 5);
    std::tie(lo, hi) = std::make_pair(hi, lo); // swap two variables through a pair
    assert(lo == 5 && hi == 1);

    // comparator on several fields without writing the logic by hand: tie gives lexicographic order
    struct Item { int x; int y; };
    Item i1{1, 9}, i2{1, 3};
    assert(std::tie(i2.x, i2.y) < std::tie(i1.x, i1.y));
}
```

## 5. Common uses

```cpp
void common_uses()
{
    // sorting a vector of pairs: default order is first, then second
    std::vector<std::pair<int, int>> v{{3, 1}, {1, 9}, {3, 0}, {2, 5}};
    std::sort(v.begin(), v.end());
    assert((v == std::vector<std::pair<int, int>>{{1, 9}, {2, 5}, {3, 0}, {3, 1}}));

    // custom order: by second descending
    std::sort(v.begin(), v.end(), [](const auto& l, const auto& r) { return l.second > r.second; });
    assert(v.front().second == 9 && v.back().second == 0);

    // priority_queue of pairs: a max-heap on first, then second
    std::priority_queue<std::pair<int, int>> maxheap;
    maxheap.push({2, 7});
    maxheap.push({5, 1});
    maxheap.push({5, 3});
    assert(maxheap.top() == std::make_pair(5, 3));

    // min-heap of {distance, node}, the Dijkstra pattern
    using DistNode = std::pair<int, int>;
    std::priority_queue<DistNode, std::vector<DistNode>, std::greater<DistNode>> minheap;
    minheap.push({7, 2});
    minheap.push({3, 9});
    assert(minheap.top() == std::make_pair(3, 9));

    // map elements are pair<const Key, Value>
    std::map<std::string, int> m;
    m.insert({"a", 1});
    m.emplace("b", 2);
    auto result = m.insert({"a", 99});         // insert returns pair<iterator, bool>
    assert(!result.second && result.first->second == 1);   // second is false: the key already existed
    int sum = 0;
    for (const auto& [key, value] : m) sum += value;       // structured bindings over a map
    assert(sum == 3);
    // for (auto& kv : m) kv.first = "z";      // does not compile: the key is const
}
```

## Applications

