---
family: "[[Sequence Containers]]"
header: "<forward_list>"
tags:
  - stl
  - forward_list
---
# forward_list

- The `std::forward_list` class is a [sequence container](https://en.cppreference.com/w/cpp/container/forward_list "cpp/container/forward_list") that stores elements in a singly linked list: O(1) insertion and removal after a known position, forward traversal only, and the smallest overhead of any sequence container.
- Implementation: every element lives in its own heap node holding the value and one next pointer. There is no stored size and no tail pointer, which is why there is no `size()` and no `back()`, and why every modifier works on the element after a given position (`before_begin()` stands for the position before the first element).

Family: [[Sequence Containers]].

## Functions and their Complexity

| Function                                         | Time                                                              |
| ------------------------------------------------ | ----------------------------------------------------------------- |
| default constructor                              | O(1)                                                              |
| count, count and value, range, `initializer_list` constructors | O(n)                                                |
| copy constructor                                 | O(n)                                                              |
| move constructor                                 | O(1)                                                              |
| `front`                                          | O(1)                                                              |
| `before_begin`, `begin`, `end`                   | O(1)                                                              |
| `empty`                              | O(1)                                                              |
| size (via `std::distance(begin(), end())`)       | O(n) (there is no `size()` member)                                |
| `push_front`, `emplace_front`, `pop_front`       | O(1)                                                              |
| `insert_after`, `emplace_after`, `erase_after` (one element) | O(1) given the iterator (finding the position is O(n)) |
| `resize`, `clear`                                | O(n)                                                              |
| `swap` (member and `std::swap`)                  | O(1)                                                              |
| `splice_after`                                   | O(1) for a whole list or one element, O(k) for a range of k elements |
| `merge`                                          | O(n)                                                              |
| `sort`                                           | O(n log n)                                                        |
| `unique`, `remove`, `remove_if`, `reverse`       | O(n)                                                              |

## Iterator and Reference Invalidation

| Operation                                        | Iterators                                   | References and pointers          | Condition |
| ------------------------------------------------ | ------------------------------------------- | -------------------------------- | --------- |
| `push_front`, `insert_after`, `emplace_after`, `emplace_front` | none                          | none                             | always    |
| `erase_after`, `pop_front`, `remove`, `unique`   | only the erased elements                    | only the erased elements         | always    |
| `clear`                                          | all                                         | all                              | always    |
| `splice_after`, `merge`                          | stay valid but now belong to the destination list | stay valid, now point into the destination | always |
| `swap`                                           | stay valid but belong to the other list (`end()` does not) | stay valid, point into the other list | always |

## Header

```cpp
#include <forward_list>
#include <cassert>    // assert, used by the demos only
#include <vector>     // source of the range constructor
#include <iterator>   // std::distance, std::next
#include <utility>    // std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::forward_list<int> f1;
    assert(f1.empty());

    std::forward_list<int> f2(3);              // 3 value-initialized elements: {0, 0, 0}
    std::forward_list<int> f3(3, 7);           // count, value: {7, 7, 7}
    std::forward_list<int> f4{3, 7};           // braces pick the initializer_list: {3, 7}, not three 7s
    assert(std::distance(f2.begin(), f2.end()) == 3);
    assert(std::distance(f3.begin(), f3.end()) == 3);
    assert(std::distance(f4.begin(), f4.end()) == 2);

    std::vector<int> src{1, 2, 3, 4};
    std::forward_list<int> f5(src.begin(), src.end());  // iterator range [first, last)
    std::forward_list<int> f6{1, 2, 3};
    assert(f5.front() == 1 && std::distance(f6.begin(), f6.end()) == 3);

    std::forward_list<int> f7(f6);             // copy
    std::forward_list<int> f8(std::move(f7));  // f7 is moved-from: valid but unspecified, reassign before reuse
    f7 = std::forward_list<int>();
    assert(f7.empty() && f8 == f6);
}
```

## 2. Element access

```cpp
void element_access()
{
    std::forward_list<int> f{10, 20, 30};

    assert(!f.empty());                        // precondition: front() on an empty list is UB
    assert(f.front() == 10);
    f.front() = 15;                            // returns a reference
    assert(f.front() == 15);

    // No back(), operator[], at() or data(): reaching the last element is O(n).
    auto it = std::next(f.begin(), 2);
    assert(*it == 30);
    assert(std::next(f.before_begin()) == f.begin());  // before_begin() is a position, never dereference it
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::forward_list<int> f;
    assert(f.empty());                         // no size(): it would cost O(n) or an extra counter

    f.push_front(1);
    f.push_front(2);
    assert(!f.empty());
    assert(std::distance(f.begin(), f.end()) == 2);   // O(n) size
    // There is no capacity() or reserve().
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::forward_list<int> f{20, 30};
    f.push_front(10);
    int x = 5;
    f.push_front(x);                           // lvalue overload (copy)
    f.emplace_front(1);
    assert((f == std::forward_list<int>{1, 5, 10, 20, 30}));

    assert(!f.empty());                        // precondition: pop_front() on an empty list is UB
    f.pop_front();
    assert((f == std::forward_list<int>{5, 10, 20, 30}));

    auto it = f.insert_after(f.before_begin(), 0);   // inserts after the position; before_begin() inserts at the front
    assert(*it == 0 && f.front() == 0);
    it = f.insert_after(it, 2, 7);             // count copies after it; returns the last inserted element
    assert((f == std::forward_list<int>{0, 7, 7, 5, 10, 20, 30}));
    f.emplace_after(f.begin(), 1);
    assert((f == std::forward_list<int>{0, 1, 7, 7, 5, 10, 20, 30}));
    // insert_after(end(), ...) is UB: the position must be before_begin() or a dereferenceable iterator

    auto prev = f.before_begin();
    for (auto cur = f.begin(); cur != f.end();) {   // erase while iterating: keep the previous position
        if (*cur == 7) cur = f.erase_after(prev);   // erases the element after prev, returns the one after it
        else { prev = cur; ++cur; }
    }
    assert((f == std::forward_list<int>{0, 1, 5, 10, 20, 30}));
    // erase_after(last element) is UB: there is nothing after it

    f.resize(8);                               // growing value-initializes the new elements
    assert(std::distance(f.begin(), f.end()) == 8);
    f.resize(2);
    assert((f == std::forward_list<int>{0, 1}));

    f.assign(2, 8);                            // replaces the whole contents
    assert((f == std::forward_list<int>{8, 8}));

    std::forward_list<int> a{1, 2}, b{9};
    a.swap(b);                                 // swaps the head pointers
    assert(a.front() == 9 && b.front() == 1);

    b.clear();
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::forward_list<int> x{1, 2}, y{9};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.front() == 9 && y.front() == 1);
}
```

## 6. List operations

Member algorithms that relink nodes instead of copying elements. `std::sort` does not work on a `forward_list` (it needs random access), so use the member `sort`.

```cpp
void list_operations()
{
    std::forward_list<int> a{1, 2, 3}, b{10, 20};
    a.splice_after(a.before_begin(), b);       // moves all of b to the front of a, O(1); b becomes empty
    assert((a == std::forward_list<int>{10, 20, 1, 2, 3}) && b.empty());

    a.sort();                                  // member sort, O(n log n), stable
    assert((a == std::forward_list<int>{1, 2, 3, 10, 20}));

    std::forward_list<int> m{4, 15};
    a.merge(m);                                // both lists must already be sorted; m becomes empty
    assert((a == std::forward_list<int>{1, 2, 3, 4, 10, 15, 20}) && m.empty());

    std::forward_list<int> u{1, 1, 2, 2, 2, 3};
    u.unique();                                // removes consecutive duplicates, so sort first for all duplicates
    assert((u == std::forward_list<int>{1, 2, 3}));

    std::forward_list<int> r{5, 2, 5, 7, 2};
    r.remove(5);                               // removes every element equal to the value
    r.remove_if([](int n) { return n == 2; });
    assert((r == std::forward_list<int>{7}));

    std::forward_list<int> v{1, 2, 3};
    v.reverse();
    assert((v == std::forward_list<int>{3, 2, 1}));
}
```

## Applications
