---
family: "[[STL/Strings/Strings|Strings]]"
header: "<string_view>"
tags:
  - stl
  - string_view
---
# string_view

- `std::string_view` (C++17) is a read-only window onto characters that someone else owns. It copies nothing, so passing it, slicing it and copying it are all O(1). It is the right parameter type for functions that only read text. See [cppreference](https://en.cppreference.com/w/cpp/string/basic_string_view).
- Implementation: two members, a `const char*` and a length. It does not own or free memory, and it does not promise a `'\0'` at the end. All operations are the read-only subset of string, and `substr` just makes a smaller pointer-and-length pair.

Family: [[STL/Strings/Strings|Strings]].

## Functions and their Complexity

`n` is the size of the view, `m` the length of the argument.

| Function                                                        | Time                                                      |
| --------------------------------------------------------------- | --------------------------------------------------------- |
| default constructor                                             | O(1)                                                      |
| from `string`, copy                                             | O(1) (no characters are copied)                           |
| from a C string                                                 | O(n) (measures the length once)                           |
| from pointer and length                                         | O(1)                                                      |
| `operator[]`, `front`, `back`, `data`                           | O(1)                                                      |
| `begin`, `end`                                                  | O(1)                                                      |
| `empty`, `size`                                                 | O(1)                                                      |
| `remove_prefix`, `remove_suffix`                                | O(1) (moves the window, the characters are untouched)     |
| `substr`                                                        | O(1) (returns a view, not a copy)                         |
| `find`, `rfind`                                                 | O(n·m) worst case                                         |
| `find_first_of`, `find_first_not_of`, `find_last_not_of`        | O(n·k), `k` is the size of the character set              |
| `==` `!=` `<` `<=` `>` `>=`                                     | O(min(n, m)), also against `string` and C strings         |
| `string(view)`                                                  | O(n) (explicit conversion, copies)                        |

## Iterator and Reference Invalidation

A view never owns its characters, so the danger is the owner changing or dying.

| Operation on the owner (or the view)                    | What happens to the view                                   | Condition                          |
| ------------------------------------------------------- | ---------------------------------------------------------- | ---------------------------------- |
| owner `string` is destroyed, or was a temporary         | view dangles                                               | always                             |
| owner `string` reallocates (`push_back`, `+=`, `reserve`, `insert`) | view dangles                                   | `size()` exceeds `capacity()`      |
| owner `string` is erased or cleared                     | view points at changed or missing characters               | always; re-create the view         |
| `remove_prefix`, `remove_suffix`, `substr`              | only the view itself changes                               | the owner is untouched             |

## Header

```cpp
#include <string_view>
#include <cassert>    // assert, used by the demos only
#include <algorithm>  // std::min
#include <stdexcept>  // std::out_of_range
#include <string>     // owner of the characters, explicit conversion target
#include <vector>     // split demo
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::string_view v1;                       // empty: size 0, data() is nullptr
    assert(v1.size() == 0 && v1.data() == nullptr);

    std::string_view v2("hello");              // from a C string: measures the length once
    std::string_view v3("hello world", 5);     // pointer + length: "hello"
    std::string s = "hello";
    std::string_view v4 = s;                   // from a std::string: no copy of the characters
    std::string_view v5(v4);                   // copy of the view
    assert(v2 == "hello" && v3 == "hello" && v4 == v5);
    assert(v4.data() == s.data());             // it points into s, not at a copy

    // std::string_view bad = std::string("tmp");   // the temporary dies at the end of the statement: v dangles
    // std::string t = v4;                          // does not compile: the conversion is explicit
    std::string t(v4);                         // explicit conversion copies the characters
    assert(t == "hello");
}
```

## 2. Element access

```cpp
void element_access()
{
    std::string_view v = "hello";
    assert(v[0] == 'h' && v.front() == 'h' && v.back() == 'o');   // unchecked; front and back are UB on empty
    // v[0] = 'H';                             // does not compile: a view is read-only
    const char* p = v.data();                  // NOT guaranteed null-terminated: never pass it to strlen or printf
    assert(*p == 'h');
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::string_view v = "hello";
    assert(v.size() == 5 && !v.empty());
    assert(std::string_view().empty());        // v.size() - 1 on an empty view wraps, as with string
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::string_view v = "  hello world  ";
    v.remove_prefix(2);                        // drop 2 chars from the front: O(1); n > size() is UB
    v.remove_suffix(2);                        // drop 2 chars from the back
    assert(v == "hello world");
    // no push_back, insert or erase: a view cannot change characters

    std::string_view t = "   trim me";
    t.remove_prefix(std::min(t.find_first_not_of(' '), t.size()));   // trim leading spaces; min guards the all-spaces case
    assert(t == "trim me");
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::string s = "abc";
    std::string_view v = "abc";
    assert(v == s && v == "abc" && s == v);    // compares with string and C strings without copying
    assert(std::string_view("ab") < std::string_view("abc") && std::string_view("abd") > v);

    std::string copy(v);                       // explicit conversion: O(n) copy
    s.clear();
    assert(copy == "abc");

    std::string t = "x";
    t += v;                                    // appending a view to a string works
    assert(t == "xabc");
    // std::string u = "x" + v;                // does not compile: no operator+ for views
}
```

## 6. String operations

```cpp
void string_view_operations()
{
    std::string_view v = "hello world, hello";
    assert(v.find("hello") == 0 && v.rfind("hello") == 13);
    assert(v.find(' ') == 5 && v.find("xyz") == std::string_view::npos);
    assert(v.find_first_of("ol") == 2 && v.find_last_not_of("o") == 16);

    assert(v.substr(6, 5) == "world");        // O(1): a view into the same buffer, no copy
    assert(v.substr(0, 5) == "hello");         // starts_with in C++17 (C++20: v.starts_with("hello"))
    bool threw = false;
    try { (void)v.substr(v.size() + 1); } catch (const std::out_of_range&) { threw = true; }   // pos > size() throws
    assert(threw);

    // splitting without allocating: every token is a view into the original text
    std::vector<std::string_view> words;
    std::string_view rest = "a b  c";
    while (!rest.empty()) {
        std::size_t sp = rest.find(' ');
        std::string_view word = rest.substr(0, sp);   // sp may be npos: takes the rest
        if (!word.empty()) words.push_back(word);
        rest.remove_prefix(sp == std::string_view::npos ? rest.size() : sp + 1);
    }
    assert((words == std::vector<std::string_view>{"a", "b", "c"}));
}
```

## Applications

- [[Word Pattern]]: the sentence is split in place with `find(' ', pos)` into `string_view` words, so no word is copied. The views stay valid because the sentence is not modified.
