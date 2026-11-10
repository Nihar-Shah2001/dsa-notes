---
family: "[[STL/Strings/Strings|Strings]]"
header: "<sstream>"
tags:
  - stl
  - stringstream
---
# stringstream

- `std::stringstream` is an input and output stream whose data lives in a string instead of a file or the console. You write into it with `<<` to build text, and read from it with `>>` and `getline` to split text or parse numbers out of it. `istringstream` is the read-only form and `ostringstream` the write-only form. See [cppreference](https://en.cppreference.com/w/cpp/io/basic_stringstream).
- Implementation: a stream object that owns a `stringbuf`, an internal string with a read position and a write position. `<<` and `>>` format and parse text through the stream's locale, which makes it flexible but slower than hand-written parsing. `str()` returns a copy of the whole buffer.

Family: [[STL/Strings/Strings|Strings]].

## Functions and their Complexity

`n` is the length of the text given or returned.

| Function                                         | Time                                                                   |
| ------------------------------------------------ | ---------------------------------------------------------------------- |
| default constructor (`stringstream`, `ostringstream`) | O(1)                                                              |
| constructor from a `string` (`stringstream`, `istringstream`) | O(n) (copies the text)                                    |
| `str()` getter                                   | O(n) (copies the whole buffer, so call it once, not in a loop)         |
| `str(s)` setter                                  | O(n) (replaces the buffer and resets the read position, but not the error flags) |
| `operator>>`                                     | O(token) (skips leading whitespace, stops at whitespace)               |
| `operator<<`                                     | O(token)                                                               |
| `getline(stream, s, delim)`                      | O(length of the piece)                                                 |
| `ignore`                                         | O(characters skipped)                                                  |
| `fail`, `eof`, `operator bool`, `clear`          | O(1)                                                                   |
| `fixed`, `setprecision`, `setw`, `setfill`       | O(1) (manipulators from `<iomanip>` and `<ios>`)                       |

## Header

```cpp
#include <sstream>
#include <cassert>    // assert, used by the demos only
#include <iomanip>    // std::setprecision, std::setw, std::setfill
#include <string>
#include <vector>
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::stringstream a;                       // empty, readable and writable
    std::stringstream b("10 20 30");           // starts with this text
    std::istringstream in("1 2 3");            // read-only
    std::ostringstream out;                    // write-only
    a << "abc";
    int x = 0;
    b >> x;
    in >> x;
    out << 42;
    assert(a.str() == "abc" && b.str() == "10 20 30" && x == 1 && out.str() == "42");   // str() returns a copy of the whole buffer
}
```

## 2. Reading with `>>`

```cpp
void reading_tokens()
{
    std::istringstream in("  alpha  beta\tgamma\n42 ");
    std::string w;
    std::vector<std::string> words;
    while (in >> w) words.push_back(w);        // >> skips whitespace; the loop ends at the first failure
    assert((words == std::vector<std::string>{"alpha", "beta", "gamma", "42"}));
    // while (!in.eof()) { in >> x; } is a bug: eof is set only after a failed read, so a trailing space causes one extra iteration

    std::istringstream nums("3 -4 5");
    int x = 0, sum = 0;
    while (nums >> x) sum += x;                // parses integers, sign included
    assert(sum == 4);

    std::istringstream bad("12 abc");
    int a = 0, b = 0;
    bad >> a;
    assert(a == 12);
    assert(!(bad >> b));                       // "abc" is not an int: failbit is set, so test the stream after each read
    assert(bad.fail());
}
```

## 3. Reading with `getline` and a delimiter

```cpp
void getline_delimiter()
{
    std::istringstream in("/home//user/./docs/");
    std::string part;
    std::vector<std::string> parts;
    while (std::getline(in, part, '/')) parts.push_back(part);   // split on '/': consecutive delimiters give empty parts
    assert((parts == std::vector<std::string>{"", "home", "", "user", ".", "docs"}));   // no extra empty part after the last '/'

    std::istringstream lines("first line\nsecond line\n");
    std::string line;
    std::getline(lines, line);                 // default delimiter '\n'; the '\n' is consumed, not stored
    assert(line == "first line");
    std::getline(lines, line);
    assert(line == "second line");
    assert(!std::getline(lines, line));        // end of input: the stream converts to false

    std::istringstream mixed("5\nhello world\n");
    int n = 0;
    mixed >> n;                                // >> leaves the '\n' in the stream
    std::getline(mixed, line);                 // so this getline returns the empty rest of line 1
    assert(n == 5 && line.empty());
    std::getline(mixed, line);                 // call mixed.ignore() after >> to skip the '\n' instead
    assert(line == "hello world");
}
```

## 4. Writing with `<<`

```cpp
void writing()
{
    std::ostringstream out;
    out << "x=" << 5 << ", y=" << 2.5 << ", c=" << 'q';   // builds text from mixed types
    assert(out.str() == "x=5, y=2.5, c=q");

    out.str("");                               // reset the contents
    assert(out.str().empty());

    std::ostringstream f;
    f << std::fixed << std::setprecision(2) << 3.14159;   // fixed-point with 2 decimals; std::to_string(double) always gives 6
    assert(f.str() == "3.14");

    std::ostringstream g;
    g << std::setw(5) << std::setfill('0') << 42;         // width 5, padded with zeros
    assert(g.str() == "00042");
}
```

## 5. State and reuse

```cpp
void state_and_reuse()
{
    std::istringstream in("1 2");
    int v = 0;
    in >> v >> v;                              // reads 1, then 2
    assert(v == 2);
    assert(!(in >> v));                        // no more tokens: failbit and eofbit are set
    assert(in.fail() && in.eof());

    in.str("7 8");                             // new text, but the error flags stay set
    in >> v;
    assert(in.fail() && v == 2);               // the read failed: v is unchanged
    in.clear();                                // reset the error flags, then set the text: str(...) alone is not enough
    in.str("7 8");
    in >> v;
    assert(v == 7);
}
```

## Applications

