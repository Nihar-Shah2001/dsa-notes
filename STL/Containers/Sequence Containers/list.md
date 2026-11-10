---
family: "[[Sequence Containers]]"
header: "<list>"
tags:
  - stl
  - list
---
# list

- The `std::list` class is a [sequence container](https://en.cppreference.com/w/cpp/container/list "cpp/container/list") that stores elements in a doubly linked list: O(1) insertion and removal anywhere once you hold an iterator, and no random access.
- Implementation: every element lives in its own heap node holding the value and two pointers (previous and next). Nodes never move, so iterators and references stay valid until their own element is erased.

Family: [[Sequence Containers]].

## Functions and their Complexity

| Function                                         | Time                                                              |
| ------------------------------------------------ | ----------------------------------------------------------------- |
| default constructor                              | O(1)                                                              |
| count, count and value, range, `initializer_list` constructors | O(n)                                                |
| copy constructor                                 | O(n)                                                              |
| move constructor                                 | O(1)                                                              |
| `front`, `back`                                  | O(1)                                                              |
| `empty`, `size`                      | O(1)                                                              |
| `push_back`, `push_front`, `emplace_back`, `emplace_front` | O(1) (allocates one node, nothing is moved)              |
| `pop_back`, `pop_front`                          | O(1)                                                              |
| `insert`, `emplace`, `erase` (one element)       | O(1) given the iterator (finding the position is O(n))            |
| `resize`, `clear`                                | O(n)                                                              |
| `swap` (member and `std::swap`)                  | O(1)                                                              |
| `splice`                                         | O(1) for a whole list or one element, O(k) for a range of k elements |
| `merge`                                          | O(n) (at most `size() + other.size() - 1` comparisons)            |
| `sort`                                           | O(n log n)                                                        |
| `unique`, `remove`, `remove_if`, `reverse`       | O(n)                                                              |

## Iterator and Reference Invalidation

| Operation                           | Iterators                                   | References and pointers          | Condition |
| ----------------------------------- | ------------------------------------------- | -------------------------------- | --------- |
| `push_back`, `push_front`, `insert`, `emplace*` | none                            | none                             | always    |
| `erase`, `pop_back`, `pop_front`, `remove`, `unique` | only the erased elements   | only the erased elements         | always    |
| `clear`                             | all                                         | all                              | always    |
| `splice`, `merge`                   | stay valid but now belong to the destination list | stay valid, now point into the destination | always |
| `swap`                              | stay valid but belong to the other list (`end()` does not) | stay valid, point into the other list | always |

## Header

```cpp
#include <list>
#include <cassert>    // assert, used by the demos only
#include <vector>     // source of the range constructor
#include <iterator>   // std::next
#include <utility>    // std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::list<int> l1;
    assert(l1.empty());

    std::list<int> l2(3);                      // 3 value-initialized elements: {0, 0, 0}
    std::list<int> l3(3, 7);                   // count, value: {7, 7, 7}
    std::list<int> l4{3, 7};                   // braces pick the initializer_list: {3, 7}, not three 7s
    assert(l2.size() == 3 && l3.size() == 3 && l4.size() == 2);

    std::vector<int> src{1, 2, 3, 4};
    std::list<int> l5(src.begin(), src.end()); // iterator range [first, last)
    std::list<int> l6{1, 2, 3};
    assert(l5.size() == 4 && l6.back() == 3);

    std::list<int> l7(l6);                     // copy
    std::list<int> l8(std::move(l7));          // l7 is moved-from: valid but unspecified, reassign before reuse
    l7 = std::list<int>();
    assert(l7.empty() && l8 == l6);
}
```

## 2. Element access

```cpp
void element_access()
{
    std::list<int> l{10, 20, 30};

    assert(!l.empty());                        // precondition: front() and back() on an empty list are UB
    assert(l.front() == 10 && l.back() == 30);

    l.front() = 15;                            // both return references
    assert(l.front() == 15);

    // No operator[], at() or data(): reaching the i-th element is O(i) by walking iterators.
    auto it = std::next(l.begin(), 1);
    assert(*it == 20);
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::list<int> l;
    assert(l.empty() && l.size() == 0);
    assert(l.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1

    l.push_back(1);
    l.push_back(2);
    assert(l.size() == 2);                     // O(1) since C++11
    // There is no capacity() or reserve().
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::list<int> l{10, 20, 30};
    l.push_back(40);
    l.push_front(5);
    int x = 50;
    l.push_back(x);                            // lvalue overload (copy)
    l.push_back(60);                           // rvalue overload (move)
    l.emplace_back(70);
    l.emplace_front(1);
    assert((l == std::list<int>{1, 5, 10, 20, 30, 40, 50, 60, 70}));

    assert(!l.empty());                        // precondition: pop_back() and pop_front() on an empty list are UB
    l.pop_back();
    l.pop_front();
    assert((l == std::list<int>{5, 10, 20, 30, 40, 50, 60}));

    auto it = std::next(l.begin(), 2);
    int& ref = *it;                            // iterators and references survive other inserts and erases
    l.insert(l.begin(), 0);                    // returns an iterator to the inserted element
    l.insert(l.end(), 2, 99);                  // count copies at the end
    assert(ref == 20 && *it == 20);

    it = l.erase(it);                          // returns the iterator after the erased element; ref is now dangling
    assert(*it == 30);
    // l.erase(l.end()) is UB; erase(end(), end()) is fine (empty range)

    for (auto cur = l.begin(); cur != l.end();) {   // erase while iterating: always reassign from erase()
        if (*cur == 99) cur = l.erase(cur);
        else ++cur;
    }
    assert((l == std::list<int>{0, 5, 10, 30, 40, 50, 60}));

    l.resize(9);                               // growing value-initializes the new elements
    assert(l.size() == 9 && l.back() == 0);
    l.resize(3);
    assert((l == std::list<int>{0, 5, 10}));

    l.assign(2, 8);                            // replaces the whole contents
    assert((l == std::list<int>{8, 8}));

    std::list<int> a{1, 2}, b{9};
    a.swap(b);                                 // swaps the head pointers and sizes
    assert(a.size() == 1 && a.front() == 9 && b.size() == 2);

    b.clear();
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::list<int> x{1, 2}, y{9};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.front() == 9 && y.size() == 2);
}
```

## 6. List operations

Member algorithms that relink nodes instead of copying elements. `std::sort` does not work on a `list` (it needs random access), so use the member `sort`.

```cpp
void list_operations()
{
    std::list<int> a{1, 2, 3}, b{10, 20};
    auto bi = b.begin();
    a.splice(a.begin(), b);                    // moves all of b in front of a, O(1); b becomes empty
    assert((a == std::list<int>{10, 20, 1, 2, 3}) && b.empty());
    assert(bi == a.begin() && *bi == 10);      // bi stays valid, now points into a

    a.splice(a.end(), a, a.begin());           // splice one element (here within the same list) to the end
    assert((a == std::list<int>{20, 1, 2, 3, 10}));

    a.sort();                                  // member sort, O(n log n), stable
    assert((a == std::list<int>{1, 2, 3, 10, 20}));

    std::list<int> m{4, 15};
    a.merge(m);                                // both lists must already be sorted; m becomes empty
    assert((a == std::list<int>{1, 2, 3, 4, 10, 15, 20}) && m.empty());

    std::list<int> u{1, 1, 2, 2, 2, 3};
    u.unique();                                // removes consecutive duplicates, so sort first for all duplicates
    assert((u == std::list<int>{1, 2, 3}));

    std::list<int> r{5, 2, 5, 7, 2};
    r.remove(5);                               // removes every element equal to the value
    r.remove_if([](int n) { return n == 2; });
    assert((r == std::list<int>{7}));

    std::list<int> v{1, 2, 3};
    v.reverse();
    assert((v == std::list<int>{3, 2, 1}));
}
```

## Applications
