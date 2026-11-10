---
family:
header: <header>
tags:
  - stl
  - container-name
---
# container name

- One-line principle: what it is and its key guarantee, e.g. LIFO, ordered unique keys, contiguous storage. Link the cppreference page.
- Implementation: how it is implemented internally (underlying structure, default and alternative containers, growth or balancing strategy).

Family: [[ ]].

## Functions and their Complexity

Quick-reference scope: list only the functions that come up often in DSA problems (interviews and contests). Leave out rare ones (allocator constructors, `max_size`, `shrink_to_fit`, node handles, `emplace_hint`, comparison operators on containers where they are not used). Keep a demo for every function that is listed.

State the assumption, e.g. the default underlying container.

| Function                       | Time |
| ------------------------------ | ---- |
| default constructor            |      |
| other constructors             |      |
| element access functions       |      |
| capacity functions             |      |
| modifiers                      |      |
| non-member functions           |      |

Where a cost is amortized, give the reason in brackets on the same row, e.g. `push_back`: O(1) amortized (reallocation doubles capacity, so the O(n) copy is spread over n pushes). Say which case is worst.

## Iterator and Reference Invalidation

Include for iterable containers (`vector`, `deque`, `list`, `map`, `unordered_map` and so on). Omit for adaptors like `stack`, `queue` and `priority_queue`, which expose no iterators.

| Operation            | Iterators | References and pointers | Condition |
| -------------------- | --------- | ----------------------- | --------- |
| `push_back` / insert |           |                         |           |
| `erase`              |           |                         |           |
| `clear`              |           |                         |           |
| `reserve` / rehash   |           |                         |           |
| `swap`               |           |                         |           |

## Header

Only the headers the demos need, including algorithm, iterator and element-type headers.

```cpp
#include <container>
#include <cassert>    // assert, used by the demos only
```

## 1. Initialization and Declaration

Different ways to declare and initialize the container (default, copy, move, range, initializer list, CTAD). It need not be limited to constructors. Edge cases go in comments at the call.

```cpp
void initialization()
{
    // default, copy, move, from range or initializer list, CTAD
    // assert(...) after each construction
}
```

## 2. Element access

```cpp
void element_access()
{
    // assert(!c.empty());   // precondition before any call that is UB on empty
    // edge cases as comments at the call
}
```

## 3. Capacity

```cpp
void capacity()
{
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    // edge cases as comments at the call: invalidated iterators or references,
    // moved-from state, exceptions, no clear(), and so on
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
}
```

## 6. Container-specific operations (optional)

Add only when the container has member algorithms beyond sections 1 to 5 (for example `list` and `forward_list`: `splice`, `merge`, `sort`, `unique`, `remove`, `reverse`). Drop otherwise.

```cpp
void container_specific_operations()
{
}
```

## Applications

- Problem note in Patterns/Topic: one line on how this container is used in the solution.