---
family: "[[STL/Strings/Strings|Strings]]"
header: "<cctype>"
tags:
  - stl
  - cctype
---
# cctype

- `<cctype>` holds the C character functions: yes/no tests such as `isdigit`, `isalpha`, `isspace`, and case conversion with `toupper` and `tolower`. They work on one character at a time and are used together with string loops and algorithms. See [cppreference](https://en.cppreference.com/w/cpp/header/cctype).
- Implementation: each function takes an `int` and returns an `int`. In most libraries it is a lookup in a 256-entry table indexed by the character code, chosen by the current C locale (the default "C" locale means plain ASCII). A test returns nonzero for true, not necessarily 1.

Family: [[STL/Strings/Strings|Strings]].

## Functions and their Complexity

Every function is O(1). The argument must be an `unsigned char` value or `EOF`, passed as `int`: cast a `char` with `static_cast<unsigned char>(c)`, because a negative `char` is undefined behavior.

| Function                       | Time | True for (default "C" locale)                              |
| ------------------------------ | ---- | ---------------------------------------------------------- |
| `isdigit(c)`                   | O(1) | `0`-`9`                                                    |
| `isalpha(c)`                   | O(1) | `a`-`z`, `A`-`Z` (accented letters are not alphabetic)    |
| `isalnum(c)`                   | O(1) | letters and digits (`_` is not alphanumeric)              |
| `isupper(c)`, `islower(c)`     | O(1) | `A`-`Z`, `a`-`z`                                           |
| `isspace(c)`                   | O(1) | space, `\t`, `\n`, `\v`, `\f`, `\r`                        |
| `ispunct(c)`                   | O(1) | printable, not a letter, digit or space (`!`, `_`, ...)    |
| `toupper(c)`, `tolower(c)`     | O(1) | returns the converted character as `int`; non-letters come back unchanged |

## Header

```cpp
#include <cctype>
#include <cassert>    // assert, used by the demos only
#include <algorithm>  // std::transform, std::count_if, std::remove_if, std::all_of
#include <string>
```

## 1. Classification

```cpp
void classification()
{
    assert(std::isdigit('7') && !std::isdigit('a'));      // the result is nonzero, not necessarily 1: test it as a condition or with != 0
    assert(std::isalpha('a') && std::isalpha('Z') && !std::isalpha('1'));
    assert(std::isalnum('a') && std::isalnum('1') && !std::isalnum('_'));
    assert(std::isupper('A') && !std::isupper('a') && std::islower('a') && !std::islower('A'));
    assert(std::isspace(' ') && std::isspace('\n') && std::isspace('\t') && !std::isspace('a'));
    assert(std::ispunct('!') && std::ispunct('_') && !std::ispunct('a'));   // '_' is punctuation: test c == '_' for identifiers

    char high = static_cast<char>(0xE9);       // negative where char is signed
    assert(std::isalpha(static_cast<unsigned char>(high)) == 0);   // cast first: isalpha(high) is UB for a negative char
}
```

## 2. Case conversion

```cpp
void case_conversion()
{
    assert(std::toupper('a') == 'A' && std::toupper('A') == 'A' && std::toupper('1') == '1');   // non-letters unchanged
    assert(std::tolower('A') == 'a' && std::tolower('a') == 'a');
    char c = static_cast<char>(std::toupper('q'));   // returns int: cast back to char (s += toupper(c) hides a narrowing)
    assert(c == 'Q');

    std::string s = "Hello, World 42";
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });   // unsigned char: safe for any byte
    assert(s == "HELLO, WORLD 42");
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    assert(s == "hello, world 42");
}
```

## 3. Characters and numbers

```cpp
void characters_and_numbers()
{
    assert('7' - '0' == 7);                    // digit char -> value
    assert(static_cast<char>('0' + 7) == '7'); // value -> digit char
    assert('d' - 'a' == 3);                    // lowercase letter -> 0-based index
    assert(static_cast<char>('a' + 3) == 'd');

    int freq[26] = {};                         // frequency table of lowercase letters
    for (char c : std::string("banana")) ++freq[c - 'a'];
    assert(freq[0] == 3 && freq['n' - 'a'] == 2 && freq['b' - 'a'] == 1);

    assert(('a' ^ 32) == 'A' && ('A' ^ 32) == 'a');   // in ASCII, upper and lower letters differ only in bit 5 (value 32)
}
```

## 4. With algorithms

```cpp
void with_algorithms()
{
    std::string s = "A man, a plan, a canal: Panama";
    std::string clean;
    for (unsigned char c : s)
        if (std::isalnum(c)) clean += static_cast<char>(std::tolower(c));   // keep letters and digits, lowercase them
    assert(clean == "amanaplanacanalpanama");
    std::string r(clean.rbegin(), clean.rend());
    assert(r == clean);                        // palindrome check ignoring punctuation and case

    std::string t = "a1b2 c3";
    // pass a lambda, not std::isdigit itself: the <locale> overload makes the bare name ambiguous
    assert(std::count_if(t.begin(), t.end(), [](unsigned char c) { return std::isdigit(c) != 0; }) == 3);
    t.erase(std::remove_if(t.begin(), t.end(), [](unsigned char c) { return std::isspace(c) != 0; }), t.end());
    assert(t == "a1b2c3");
    assert(std::all_of(clean.begin(), clean.end(), [](unsigned char c) { return std::islower(c) != 0; }));
}
```

## Applications

