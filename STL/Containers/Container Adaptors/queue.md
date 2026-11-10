---
family: "[[Container Adaptors]]"
header: "<queue>"
tags:
  - stl
  - queue
---
# queue

- The `std::queue` class is a [container adaptor](https://en.cppreference.com/w/cpp/container/queue "cpp/container/queue") that gives the programmer the functionality of a queue - specifically, a FIFO (first-in, first-out) data structure: elements are pushed at the back and popped from the front.
- Implementation: adaptor over an underlying container (`deque` by default; `list` also works). The container must provide `push_back` and `pop_front`, so `vector` does not compile.

Family: [[Container Adaptors]].

## Functions and their Complexity

Assumes the default `deque` as the underlying container.

| Function                                     | Time                                             |
| -------------------------------------------- | ------------------------------------------------ |
| default constructor                          | O(1)                                             |
| copy constructor                             | O(n)                                             |
| move constructor                             | O(1)                                             |
| `front`, `back`                              | O(1)                                             |
| `empty`, `size`                              | O(1)                                             |
| `push`, `emplace`                            | O(1) (`push_back` on a `deque` or `list` never moves existing elements) |
| `pop`                                        | O(1)                                             |
| `swap` (member and `std::swap`)              | O(1)                                             |

## Header

```cpp
#include <queue>
#include <cassert>    // assert, used by the demos only
#include <deque>      // default underlying container
#include <list>       // alternative underlying container
#include <string>     // element type in the emplace demo
#include <utility>    // std::move, std::swap, std::pair
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::queue<int> q1;
    assert(q1.empty());

    std::deque<int> dq{1, 2, 3};
    std::queue<int> q2(dq);                    // dq.front() (1) becomes the front, dq.back() (3) the back
    assert(q2.front() == 1 && q2.back() == 3);

    std::queue<int> q4(q2);                    // copy
    std::queue<int> q5(std::move(q4));         // q4 is moved-from: reassign before reuse
    q4 = std::queue<int>();
    assert(q4.empty() && q5.size() == 3);

    std::queue<int, std::list<int>> ql(std::list<int>{7, 8, 9});  // list as underlying container
    assert(ql.front() == 7 && ql.back() == 9);
    // std::queue<int, std::vector<int>> does not compile: vector has no pop_front
}
```

## 2. Element access

```cpp
void element_access()
{
    std::queue<int> q(std::deque<int>{10, 20, 30});

    assert(!q.empty());                        // precondition: front() and back() on an empty queue are UB
    assert(q.front() == 10 && q.back() == 30); // only the two ends are reachable, no iteration or indexing

    q.front() = 15;                            // non-const versions return T&, so they can modify
    q.back() = 35;
    assert(q.front() == 15 && q.back() == 35);

}
```

## 3. Capacity

```cpp
void capacity()
{
    std::queue<int> q(std::deque<int>{10, 20, 30});
    assert(!q.empty());
    assert(q.size() == 3);

    std::queue<int> e;
    assert(e.empty() && e.size() == 0);        // an empty queue is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::queue<int> q(std::deque<int>{10, 20, 30});
    q.push(40);                                // may throw std::bad_alloc if memory runs out
    int v = 50;
    q.push(v);                                 // lvalue overload (copy)
    q.push(60);                                // rvalue overload (move)
    assert(q.size() == 6 && q.back() == 60 && q.front() == 10);

    std::queue<std::pair<int, std::string>> pq;
    pq.emplace(1, "one");                      // constructs in place, no temporary pair
    pq.emplace(2, "two");

    int front_val = q.front();                 // pop() returns void: copy front() first
    assert(!q.empty());                        // precondition: pop() on an empty queue is UB
    q.pop();
    assert(front_val == 10 && q.front() == 20);
    // int& r = q.front(); q.pop(); use(r);    // r dangles: pop() destroys the element

    std::queue<int> a, b;
    a.push(1); a.push(2);
    b.push(9);
    a.swap(b);                                 // swaps the underlying containers
    assert(a.size() == 1 && a.front() == 9 && b.size() == 2 && b.front() == 1);


    b = std::queue<int>();                     // no clear(): assign an empty queue...
    assert(b.empty());
    while (!a.empty()) a.pop();                // ...or pop in a loop, which is safe on empty
    assert(a.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::queue<int> x, y;
    x.push(1); x.push(2);
    y.push(9);

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.front() == 9 && y.size() == 2 && y.front() == 1);
}
```

## Applications
