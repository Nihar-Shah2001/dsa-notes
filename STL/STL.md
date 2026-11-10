---
type: hub
topic: stl
tags: [stl, hub]
---
# STL

The C++ Standard Template Library is a set of generic, ready-made data structures and algorithms that work together through iterators. It matters because it lets you write correct, fast code in a few lines instead of rewriting a vector, a heap or a sort each time, which is what interviews and contests expect.

## Components

- [[Containers]]: classes that store data (`vector`, `map`, `set`, `priority_queue`, ...).
- [[Algorithms]]: functions that work on data (`sort`, `lower_bound`, `accumulate`, `next_permutation`, ...).
- [[Iterators]]: the pointer-like glue that lets any algorithm run on any suitable container.
- [[STL/Strings/Strings|Strings]]: text handling (`string`, `string_view`, character functions, `stringstream`).
- [[Utilities]]: small building-block types such as `pair`.
- [[Competitive Coding Tips]]: fast I/O, complexity targets and the pitfalls that cost time in contests and interviews.

## Benefits

- **Reuse:** tested implementations of the structures you would otherwise write by hand.
- **Speed:** documented complexity guarantees and well-optimized code.
- **Generic:** one `sort` works on `vector<int>`, `vector<string>` and your own types.
- **Composable:** swapping `vector` for `deque` often changes one line, because algorithms only ask for an iterator category.
- **Less error-prone:** no manual memory management or hand-rolled heaps.
- **Portable:** the same code runs on any standard-conforming compiler.

## References

- [Containers library - cppreference.com](https://en.cppreference.com/cpp/container)
- [Algorithms library - cppreference.com](https://en.cppreference.com/cpp/algorithm)
