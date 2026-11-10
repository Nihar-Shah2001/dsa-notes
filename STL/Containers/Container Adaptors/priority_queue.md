---
family: "[[Container Adaptors]]"
header: "<queue>"
tags:
  - stl
  - priority_queue
---
# priority_queue

- The `std::priority_queue` class is a [container adaptor](https://en.cppreference.com/w/cpp/container/priority_queue "cpp/container/priority_queue") that provides constant-time access to the largest element (by default) and logarithmic-time insertion and removal. Only the top element is reachable.
- Implementation: a binary heap stored in an underlying container (`vector` by default; `deque` also works) and maintained with `std::push_heap` and `std::pop_heap`. The largest element, by the comparator, is always at the front of the container. It lives in `<queue>`, not its own header.

Family: [[Container Adaptors]].

## Functions and their Complexity

Assumes the default `vector` as the underlying container and `std::less` as the comparator.

| Function                                     | Time                                                              |
| -------------------------------------------- | ----------------------------------------------------------------- |
| default constructor                          | O(1)                                                              |
| comparator and container constructor         | O(n) (copies the container, then builds the heap with `std::make_heap`) |
| iterator range constructor                   | O(n) (heapify in linear time, not n pushes)                       |
| copy constructor                             | O(n)                                                              |
| move constructor                             | O(1)                                                              |
| `top`                                        | O(1)                                                              |
| `empty`, `size`                              | O(1)                                                              |
| `push`, `emplace`                            | O(log n) (sift up; plus amortized O(1) for the `vector` append, which doubles its buffer when full) |
| `pop`                                        | O(log n) (move the last element to the root, then sift down)      |
| `swap` (member and `std::swap`)              | O(1)                                                              |

There are no comparison operators for `priority_queue`.

## Header

```cpp
#include <queue>
#include <cassert>    // assert, used by the demos only
#include <vector>     // default underlying container
#include <functional> // std::greater, std::less
#include <string>     // element type in the emplace demo
#include <utility>    // std::move, std::swap, std::pair
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::priority_queue<int> p1;               // max-heap: std::less<int> puts the largest on top
    assert(p1.empty());

    std::priority_queue<int, std::vector<int>, std::greater<int>> minq;  // min-heap: smallest on top
    minq.push(3); minq.push(1);
    assert(minq.top() == 1);

    std::priority_queue<int, std::vector<int>, std::greater<int>> minq2{std::greater<int>()};  // braces: parentheses here parse as a function declaration
    assert(minq2.empty());

    std::vector<int> v{3, 1, 4, 1, 5};
    std::priority_queue<int> p2(v.begin(), v.end());                      // iterator range: heapify in O(n)
    std::priority_queue<int> p3(std::less<int>(), std::vector<int>{2, 7, 1});  // comparator and container: heapify in O(n)
    assert(p2.top() == 5 && p3.top() == 7 && p2.size() == 5);

    std::priority_queue<int> p4(p2);           // copy
    std::priority_queue<int> p5(std::move(p4)); // p4 is moved-from: valid but unspecified, reassign before reuse
    p4 = std::priority_queue<int>();
    assert(p4.empty() && p5.size() == 5);

    auto by_first = [](const std::pair<int, int>& a, const std::pair<int, int>& b) { return a.first > b.first; };
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(by_first)> p7(by_first);  // lambda comparator must be passed in (not default constructible before C++20)
    p7.push({5, 0}); p7.push({2, 1});
    assert(p7.top().first == 2);               // smallest first: the Dijkstra pattern
}
```

## 2. Element access

```cpp
void element_access()
{
    std::priority_queue<int> p;
    p.push(5); p.push(1); p.push(8); p.push(3);

    assert(!p.empty());                        // precondition: top() on an empty priority_queue is UB
    assert(p.top() == 8);                      // the largest by the comparator; no other element is reachable

    // top() returns const T&: the top cannot be modified in place, since that could break the heap.
    // int& r = const_cast<int&>(p.top());     // would compile, but changing the key corrupts the heap order
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::priority_queue<int> p;
    p.push(5); p.push(1); p.push(8);
    assert(!p.empty());
    assert(p.size() == 3);

    std::priority_queue<int> e;
    assert(e.empty() && e.size() == 0);        // an empty priority_queue is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::priority_queue<int> p;
    p.push(5);                                 // may throw std::bad_alloc if memory runs out
    int x = 1;
    p.push(x);                                 // lvalue overload (copy)
    p.push(8);                                 // rvalue overload (move)
    p.push(3);
    assert(p.size() == 4 && p.top() == 8);

    int expected[] = {8, 5, 3, 1};             // pop order is sorted, largest first
    for (int e : expected) {
        assert(!p.empty());                    // precondition: pop() on an empty priority_queue is UB
        int top_val = p.top();                 // pop() returns void: copy top() first
        p.pop();
        assert(top_val == e);
    }
    assert(p.empty());
    // const int& r = p.top(); p.pop(); use(r);  // r dangles: pop() destroys the element
    // Among equal elements the pop order is unspecified: the heap is not stable.

    std::priority_queue<std::pair<int, std::string>> ps;
    ps.emplace(1, "one");                      // constructs in place, no temporary pair
    ps.emplace(2, "two");
    assert(ps.top().second == "two");          // pairs compare first, then second

    std::priority_queue<int> a, b;
    a.push(1); a.push(2);
    b.push(9);
    a.swap(b);                                 // swaps the underlying containers and comparators
    assert(a.size() == 1 && a.top() == 9 && b.size() == 2 && b.top() == 2);


    b = std::priority_queue<int>();            // no clear(): assign an empty priority_queue...
    assert(b.empty());
    while (!a.empty()) a.pop();                // ...or pop in a loop, which is safe on empty
    assert(a.empty());
    // No decrease-key and no erase of an arbitrary element: push the new value and skip stale ones on pop (lazy deletion).
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::priority_queue<int> x, y;
    x.push(1); x.push(2);
    y.push(9);

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.top() == 9 && y.size() == 2 && y.top() == 2);
}
```

## Applications
