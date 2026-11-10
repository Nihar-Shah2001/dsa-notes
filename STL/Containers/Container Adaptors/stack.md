---
family: "[[Container Adaptors]]"
header: "<stack>"
tags:
  - stl
  - stack
---
# stack

- The `std::stack` class is a [container adaptor](https://en.cppreference.com/cpp/container#Container_adaptors "cpp/container") that gives the programmer the functionality of a [stack](https://en.wikipedia.org/wiki/Stack_\(abstract_data_type\) "enwiki:Stack (abstract data type)") - specifically, a LIFO (last-in, first-out) data structure.
- Implementation: adaptor over an underlying container (`deque` by default; `vector`, `list` also work).

Family: [[Container Adaptors]].

## Functions and their Complexity

Assumes the default `deque` as the underlying container.

| Function                                     | Time                                             |
| -------------------------------------------- | ------------------------------------------------ |
| default constructor                          | O(1)                                             |
| copy constructor                             | O(n)                                             |
| move constructor                             | O(1)                                             |
| `top`                                        | O(1)                                             |
| `empty`                                      | O(1)                                             |
| `size`                                       | O(1)                                             |
| `push`                                       | O(1) amortized (underlying `vector` reallocates by doubling; `deque` is plain O(1)) |
| `emplace`                                    | O(1) amortized (same reason as `push`)           |
| `pop`                                        | O(1)                                             |
| `swap` (member and `std::swap`)              | O(1)                                             |

## Header

```cpp
#include <stack>
#include <cassert>    // assert, used by the demos only
#include <deque>      // default underlying container
#include <list>       // alternative underlying container
#include <vector>     // alternative underlying container
#include <string>     // element type in the emplace demo
#include <utility>    // std::move, std::swap, std::pair
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::stack<int> s1;
    assert(s1.empty());

    std::deque<int> dq{1, 2, 3};
    std::stack<int> s2(dq);                    // dq.back() (3) becomes the top
    assert(s2.size() == 3 && s2.top() == 3);

    std::stack<int> s4(s2);
    std::stack<int> s5(std::move(s4));         // s4 is moved-from: reassign before reuse
    s4 = std::stack<int>();
    assert(s4.empty() && s5.size() == 3);

    std::stack<int, std::vector<int>> sv(std::vector<int>{4, 5, 6});
    std::stack<int, std::list<int>> sl(std::list<int>{7, 8, 9});
    assert(sv.top() == 6 && sl.top() == 9);
}
```

## 2. Element access

```cpp
void element_access()
{
    std::stack<int> s(std::deque<int>{10, 20, 30});

    assert(!s.empty());                        // precondition: top() on an empty stack is undefined behavior
    assert(s.top() == 30);                     // only the top is reachable

    s.top() = 35;                              // non-const top() returns T&
    assert(s.top() == 35);

}
```

## 3. Capacity

```cpp
void capacity()
{
    std::stack<int> s(std::deque<int>{10, 20, 30});
    assert(!s.empty());
    assert(s.size() == 3);

    std::stack<int> e;
    assert(e.empty() && e.size() == 0);        // an empty stack is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps to a huge number, not -1
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::stack<int> s(std::deque<int>{10, 20, 30});
    s.push(40);                                // may throw std::bad_alloc if memory runs out
    int v = 50;
    s.push(v);                                 // lvalue overload (copy)
    s.push(60);                                // rvalue overload (move)
    assert(s.size() == 6 && s.top() == 60);

    std::stack<std::pair<int, std::string>> ps;
    ps.emplace(1, "one");                      // constructs in place, no temporary pair
    ps.emplace(2, "two");

    int top_val = s.top();                     // pop() returns void: copy top() first
    assert(!s.empty());                        // precondition: pop() on an empty stack is undefined behavior
    s.pop();
    assert(top_val == 60 && s.top() == 50);
    // int& r = s.top(); s.pop(); use(r);      // r dangles: pop() destroys the element
    // int& r = s.top(); s.push(1); use(r);    // r may dangle if the underlying container reallocates

    std::stack<int> a, b;
    a.push(1); a.push(2);
    b.push(9);
    a.swap(b);                                 // swaps the underlying containers
    assert(a.size() == 1 && a.top() == 9 && b.size() == 2 && b.top() == 2);


    b = std::stack<int>();                     // no clear(): assign an empty stack...
    assert(b.empty());
    a.push(1); a.push(2);
    while (!a.empty()) a.pop();                // ...or pop in a loop, which is safe on empty
    assert(a.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::stack<int> x, y;
    x.push(1); x.push(2);
    y.push(9);

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.top() == 9 && y.size() == 2 && y.top() == 2);
}
```

Checked with g++ (libstdc++): `pop()` and `top()` on an empty stack run silently by default, and abort once built with `-D_GLIBCXX_ASSERTIONS`. Use that flag while debugging.

## Applications

- [[Valid Parentheses]]: matching brackets, push the closer each opener expects.
- [[Simplify Path]]: `..` pops the last directory, a name pushes. The output string itself is the stack, so it runs in place with O(1) extra space.
- [[Min Stack]]: keep the minimum in one variable and encode the previous minimum into the entry that replaces it.
- [[Evaluate Reverse Polish Notation]]: push numbers, an operator pops two operands and pushes the result.
