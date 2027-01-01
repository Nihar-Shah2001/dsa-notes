---
family: "[[STL/Strings/Strings|Strings]]"
header: "<string>"
tags:
  - stl
  - string
---
# string

- `std::string` is a resizable sequence of `char` stored contiguously in memory, with text operations built in: concatenation, searching, substrings and comparison. It is the alias `basic_string<char>`. See [cppreference](https://en.cppreference.com/w/cpp/string/basic_string).
- Implementation: a dynamic array like `vector<char>`, holding a pointer, a size and a capacity, with a `'\0'` kept after the last character so `c_str()` is free. Capacity grows geometrically, so appending is amortized O(1). Most libraries use the small string optimization (SSO): a short string (about 15 characters in libstdc++, 22 in libc++) lives inside the object itself, with no heap allocation.

Family: [[STL/Strings/Strings|Strings]]. Behaves like vector of `char`.

## Functions and their Complexity

`n` is the size of the string, `m` the length of the argument, `k` the number of characters in a character set. `npos` is `string::npos`, which equals `(size_t)-1`.

| Function                                                        | Time                                                                                              |
| --------------------------------------------------------------- | ------------------------------------------------------------------------------------------------- |
| default constructor                                             | O(1)                                                                                              |
| C string, count and char, iterator range, `initializer_list` constructors | O(n)                                                                                    |
| copy constructor                                                | O(n)                                                                                              |
| move constructor                                                | O(1) (O(n) for a short string stored inline by SSO)                                               |
| `operator[]`, `at`, `front`, `back`, `c_str`, `data`            | O(1)                                                                                              |
| `begin`, `end`, `rbegin`, `rend`                                | O(1)                                                                                              |
| `empty`, `size`, `length`, `capacity`                           | O(1)                                                                                              |
| `reserve`                                                       | O(n) (only when it reallocates)                                                                   |
| `resize`                                                        | O(n)                                                                                              |
| `clear`                                                         | O(1) in practice (size becomes 0, capacity is kept)                                               |
| `push_back`                                                     | O(1) amortized (a full buffer is copied into one about twice as big, so the O(n) copy is spread over n pushes; worst single call is O(n)) |
| `pop_back`                                                      | O(1)                                                                                              |
| `operator+=`, `append`                                          | O(m) amortized (same doubling reason as `push_back`)                                              |
| `insert`, `replace`                                             | O(n) (shifts the tail)                                                                            |
| `erase`                                                         | O(n) (shifts the tail; erasing from `pos` to the end does not shift anything)                     |
| `swap` (member and `std::swap`)                                 | O(1)                                                                                              |
| `find`, `rfind`                                                 | O(n·m) worst case                                                                                 |
| `find_first_of`, `find_last_of`, `find_first_not_of`, `find_last_not_of` | O(n·k)                                                                                   |
| `substr`                                                        | O(len) (copies `len` characters)                                                                  |
| `compare`, `==` `!=` `<` `<=` `>` `>=`                          | O(min(n, m)), lexicographic by character value                                                    |
| `operator+`                                                     | O(n + m) (builds a new string)                                                                    |
| `stoi`, `stoll`, `stod`, `to_string`                            | O(length of the text or digits)                                                                   |

## Iterator and Reference Invalidation

References, pointers and `c_str()` / `data()` results follow the same rules as iterators.

| Operation                                                   | Iterators and references                                     | Condition                                          |
| ----------------------------------------------------------- | ------------------------------------------------------------ | -------------------------------------------------- |
| `push_back`, `+=`, `append`, `insert`, `replace`, `resize` growing, `reserve` | all invalid if it reallocates, otherwise at and after the change | reallocation when the new size exceeds `capacity()` |
| `erase`, `pop_back`                                         | at and after the erased position                             | always                                             |
| `clear`                                                     | all                                                          | always                                             |
| `swap`, move                                                | may be invalidated: with SSO the characters of a short string live inside the object and move with it | always; re-take them afterwards |
| `operator[]`, `at`, `find`, `substr`, `compare`             | none                                                         | read-only                                          |

## Header

```cpp
#include <string>
#include <cassert>    // assert, used by the demos only
#include <algorithm>  // std::sort, std::reverse, std::remove
#include <cstddef>    // std::size_t
#include <stdexcept>  // std::out_of_range, std::invalid_argument
#include <utility>    // std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::string s1;
    assert(s1.empty());

    std::string s2("hello");                   // from a C string
    std::string s3(3, 'x');                    // count, char: "xxx"
    std::string s4{'a', 'b', 'c'};             // initializer list: "abc"
    std::string s5(s2.begin(), s2.begin() + 2);   // iterator range [first, last): "he"
    std::string s6 = "hi";                     // copy-initialization from a literal
    assert(s2 == "hello" && s3 == "xxx" && s4 == "abc" && s5 == "he" && s6 == "hi");

    std::string s7(s2);                        // copy
    std::string s8(std::move(s7));             // move: s7 is valid but unspecified
    s7.clear();                                // clear or reassign before reusing it
    assert(s8 == "hello" && s7.empty());

    std::string s9("text\0more");              // the C-string constructor stops at '\0'
    assert(s9.size() == 4);
}
```

## 2. Element access

```cpp
void element_access()
{
    std::string s = "hello";
    assert(s[0] == 'h');                       // unchecked: UB if i > size(); s[size()] is '\0' and may be read
    s[0] = 'H';                                // non-const operator[] returns char&
    assert(s.at(1) == 'e');                    // bounds checked
    bool threw = false;
    try { (void)s.at(10); } catch (const std::out_of_range&) { threw = true; }   // at() throws instead of UB
    assert(threw);
    assert(s.front() == 'H' && s.back() == 'o');   // UB on an empty string
    assert(s[s.size()] == '\0');

    const char* p = s.c_str();                 // null-terminated; invalid after any modification of s
    assert(std::string(p) == "Hello" && s.data() == p);

    char* w = &s[0];                           // contiguous and writable since C++11
    w[1] = 'E';
    assert(s == "HEllo");
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::string s;
    assert(s.empty() && s.size() == 0 && s.length() == 0);   // size() and length() are the same
    assert(s.size() - 1 == static_cast<std::size_t>(-1));    // size() is unsigned: on an empty string size() - 1 wraps, test i + 1 < s.size() instead

    s.reserve(100);                            // allocate ahead: capacity() >= 100, size unchanged
    assert(s.capacity() >= 100 && s.size() == 0);

    s = "abc";
    s.resize(5, '-');                          // grow, fill the new chars: "abc--"
    assert(s == "abc--");
    s.resize(2);                               // shrink: "ab"
    assert(s == "ab");
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::string s = "abc";
    s.push_back('d');                          // "abcd"
    s += "ef";                                 // append a C string
    s += 'g';                                  // append a char
    s.append(3, 'x');                          // append count copies
    assert(s == "abcdefgxxx");
    // s = s + "x" inside a loop builds a new string each time and is O(n^2) in total: use +=

    s.pop_back();                              // remove the last char, UB if empty
    assert(s == "abcdefgxx");
    s.insert(0, "<<");                         // insert at a position
    s.insert(s.begin(), '[');                  // insert a char at an iterator
    assert(s == "[<<abcdefgxx");

    s.erase(0, 3);                             // erase(pos, len): removes "[<<"
    s.erase(s.begin());                        // erase one char by iterator, removes 'a'
    assert(s == "bcdefgxx");
    s.erase(s.find('x'));                      // erase(pos): from pos to the end
    assert(s == "bcdefg");

    s.replace(0, 2, "BC");                     // replace(pos, len, str)
    assert(s == "BCdefg");

    std::string t = "other";
    s.swap(t);
    assert(s == "other" && t == "BCdefg");
    s.clear();
    assert(s.empty());

    std::string u = "a-b-c";
    u.erase(std::remove(u.begin(), u.end(), '-'), u.end());   // erase-remove idiom (C++20: std::erase(u, '-'))
    assert(u == "abc");

    std::string e = "e";
    e += 'a' + 1;                              // 'a' + 1 is an int converted to char: appends 'b', not the text "98"
    assert(e == "eb");
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::string a = "abc", b = "abd";
    assert(a + b == "abcabd");                 // operator+ builds a new string
    assert(a + "!" == "abc!" && "!" + a == "!abc" && a + 'x' == "abcx");
    // "ab" + "cd" does not compile: it adds two pointers. Write std::string("ab") + "cd"
    assert(a == "abc" && a != b && a < b && a <= b && b > a && b >= a);   // lexicographic by char value
    assert(std::string("ab") < std::string("abc"));   // a proper prefix is smaller
    assert(std::string("Z") < std::string("a"));      // 'Z' (90) < 'a' (97): case matters
    std::swap(a, b);
    assert(a == "abd" && b == "abc");

    // conversions between strings and numbers
    assert(std::stoi("42") == 42 && std::stoi("-7abc") == -7);   // stops at the first invalid char
    assert(std::stoll("9000000000") == 9000000000LL);
    assert(std::stod("3.5") == 3.5);
    assert(std::to_string(123) == "123" && std::to_string(-5) == "-5");
    assert(std::to_string(1.5) == "1.500000");           // doubles print 6 decimals
    bool threw = false;
    try { (void)std::stoi("abc"); } catch (const std::invalid_argument&) { threw = true; }   // nothing to parse
    assert(threw);                                       // a value too big for int throws std::out_of_range
    assert('7' - '0' == 7 && static_cast<char>('0' + 7) == '7');   // digit char <-> number
}
```

## 6. String operations

```cpp
void string_operations()
{
    std::string s = "hello world, hello";

    // searching: every find returns npos when nothing matches
    assert(s.find("hello") == 0);              // first occurrence
    assert(s.find("hello", 1) == 13);          // search from position 1
    assert(s.find('o') == 4);
    assert(s.find("xyz") == std::string::npos);   // npos is (size_t)-1: compare with npos, never with an int
    assert(s.rfind("hello") == 13);            // last occurrence
    assert(s.find_first_of("ol") == 2);        // first char that is any of 'o', 'l'
    assert(s.find_first_not_of("hel") == 4);   // first char that is none of 'h', 'e', 'l'
    assert(s.find_last_not_of("o") == 16);

    // substrings
    assert(s.substr(6, 5) == "world");         // substr(pos, len) copies len chars
    assert(s.substr(13) == "hello");           // to the end
    assert(s.substr(s.size()) == "");          // pos == size() is an empty string
    bool threw = false;
    try { (void)s.substr(s.size() + 1); } catch (const std::out_of_range&) { threw = true; }   // pos > size() throws
    assert(threw);

    // comparison and prefix / suffix checks
    assert(s.compare("hello") > 0);            // <0, 0, >0
    assert(s.rfind("hello", 0) == 0);          // starts_with in C++17 (C++20: s.starts_with("hello"))
    assert(s.size() >= 5 && s.compare(s.size() - 5, 5, "hello") == 0);   // ends_with in C++17

    // trimming
    std::string t = "  pad  ";
    t.erase(0, t.find_first_not_of(' '));      // an all-space string gives npos here and is cleared: still safe
    t.erase(t.find_last_not_of(' ') + 1);      // npos + 1 wraps to 0 for an empty string: erase(0) is safe
    assert(t == "pad");

    // algorithms work through iterators
    std::string r = "cab";
    std::sort(r.begin(), r.end());
    assert(r == "abc");
    std::reverse(r.begin(), r.end());
    assert(r == "cba");
    int count = 0;
    for (char c : s) if (c == 'l') ++count;    // range-for over the characters
    assert(count == 5);
}
```

## Applications

- [[Ransom Note]]: range-for over two `string`s, with the `size()` comparison used as a quick reject and `c - 'a'` as the letter index.
- [[Isomorphic Strings]]: `const string&` parameters, a `size_t` index loop, and `static_cast<int>(i)` when storing the position.
- [[Palindrome Number]]: the first versions used `to_string(x)` and `std::equal(s.begin(), s.begin() + s.size() / 2, s.rbegin())`; the saved solution needs no string.
- [[Summary Ranges]]: `to_string(int)` builds each number, and `+` joins `"a->b"`; the ternary builds a range string in one expression pushed to a `vector<string>`.
