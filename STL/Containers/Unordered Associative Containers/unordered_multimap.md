---
family: "[[Unordered Associative Containers]]"
header: "<unordered_map>"
tags:
  - stl
  - unordered_multimap
---
# unordered_multimap

- The `std::unordered_multimap` class is an [associative container](https://en.cppreference.com/w/cpp/container/unordered_multimap "cpp/container/unordered_multimap") that stores key-value pairs in no particular order like unordered_map, but allows several pairs with the same key. Search, insertion and removal are O(1) on average and O(n) in the worst case.
- Implementation: the same hash table with separate chaining as `unordered_map`, with no uniqueness check on insert. Pairs with equal keys hash to the same bucket and are kept adjacent in the chain, which is what makes `equal_range` return one contiguous run. There is no `operator[]` or `at`.

Family: [[Unordered Associative Containers]]. Header: `<unordered_map>` (there is no `<unordered_multimap>`). For unique keys see unordered_map.

## Functions and their Complexity

Average cases assume a good hash function. The worst case happens when many keys land in one bucket.

| Function                                                   | Time                                                                                                                  |
| ---------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------- |
| default constructor                                        | O(1)                                                                                                                  |
| range, `initializer_list` constructors                     | O(n) average, O(n²) worst                                                                                             |
| move constructor                                           | O(1)                                                                                                                  |
| `begin`, `end`                                             | O(1)                                                                                                                  |
| `empty`, `size`                                            | O(1)                                                                                                                  |
| `find`, `contains` (C++20)                                 | O(1) average, O(n) worst (a long collision chain)                                                                     |
| `count`, `equal_range`                                     | O(1 + k) average, O(n) worst, k is the number of matches                                                              |
| `insert`, `emplace` (one element)          | O(1) average, O(n) worst (an insert that triggers a rehash costs O(n), spread over the inserts that filled the table) |
| `insert` (range of k elements)                             | O(k) average, O(k(n + k)) worst                                                                                       |
| `erase(key)`                                               | O(1 + k) average, k is the number erased, O(n) worst                                                                  |
| `erase(iterator)`                                          | O(1) average, O(n) worst                                                                                              |
| `erase(first, last)`                                       | O(k) average, k is the number erased                                                                                  |
| `clear`                                                    | O(n)                                                                                                                  |
| `swap` (member and `std::swap`)                            | O(1)                                                                                                                  |
| `reserve`                                        | O(n) average, O(n²) worst (every element is re-bucketed)                                                              |
| `bucket_count`, `load_factor`, `max_load_factor`           | O(1)                                                                                                                  |

## Iterator and Reference Invalidation

| Operation                           | Iterators                                                     | References and pointers                          | Condition |
| ----------------------------------- | ------------------------------------------------------------- | ------------------------------------------------ | --------- |
| `insert`, `emplace` | all invalid if it triggers a rehash, otherwise none           | none (nodes never move, even across a rehash)    | rehash when `size()` would exceed `max_load_factor() * bucket_count()` |
| `erase`                             | only the erased elements                                      | only the erased elements                         | always    |
| `clear`                             | all                                                           | all                                              | always    |
| `reserve`                 | all                                                           | none                                             | always (a request that does not grow the table may do nothing) |
| `swap`                              | stay valid but belong to the other container (`end()` does not) | stay valid, point into the other container     | always    |

## Header

```cpp
#include <unordered_map>
#include <cassert>    // assert, used by the demos only
#include <string>     // mapped type in the demos
#include <vector>     // source of the range constructor
#include <iterator>   // std::distance
#include <cstddef>    // std::size_t
#include <cstdint>    // std::uint64_t
#include <chrono>     // std::chrono::steady_clock, used by the randomized hash
#include <utility>    // std::pair, std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::unordered_multimap<int, std::string> m1;
    assert(m1.empty());
    std::unordered_multimap<int, std::string> m3{{2, "b"}, {1, "a"}, {1, "c"}};  // repeated keys kept; iteration order is unspecified
    assert(m3.size() == 3 && m3.count(1) == 2);

    std::vector<std::pair<int, std::string>> v{{5, "x"}, {5, "y"}};
    std::unordered_multimap<int, std::string> m4(v.begin(), v.end());  // iterator range of pairs
    assert(m4.size() == 2);
    // A custom hash (see unordered_set) is passed as the third template argument.

    std::unordered_multimap<int, std::string> m5(m3);  // copy
    std::unordered_multimap<int, std::string> m6(std::move(m5));  // m5 is moved-from: valid but unspecified, reassign before reuse
    m5 = std::unordered_multimap<int, std::string>();
    assert(m5.empty() && m6 == m3);
}
```

## 2. Element access

An `unordered_multimap` has no `operator[]` or `at`: one key can have several values, so there is no single value to return. Elements are reached by iterating in an unspecified order; lookup by key is in section 6.

```cpp
void element_access()
{
    std::unordered_multimap<int, std::string> m{{1, "a"}, {1, "b"}, {2, "c"}};

    assert(!m.empty());                        // precondition: dereferencing begin() == end() on an empty multimap is UB
    int key = m.begin()->first;                // an arbitrary pair: the order is unspecified, and there is no rbegin()
    assert(key == 1 || key == 2);

    m.begin()->second = "z";                   // the mapped value is editable
    // m.begin()->first = 5;                   // does not compile: the key is const

    int total = 0;
    for (const auto& [k, value] : m) total += k;  // C++17 structured bindings, unspecified order
    assert(total == 1 + 1 + 2);
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::unordered_multimap<int, std::string> m{{1, "a"}, {1, "b"}};
    assert(!m.empty());
    assert(m.size() == 2);                     // size counts every pair, duplicates included

    std::unordered_multimap<int, std::string> e;
    assert(e.empty() && e.size() == 0);        // an empty multimap is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
    // Bucket_count() and load_factor() work as in unordered_set.
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::unordered_multimap<int, std::string> m;
    auto it1 = m.insert({1, "a"});             // always succeeds, returns only an iterator
    auto it2 = m.insert({1, "b"});
    assert(it1 != it2 && m.count(1) == 2);

    m.insert({{2, "c"}, {3, "d"}});            // initializer_list
    m.emplace(3, "e");                         // constructs the pair in place, returns an iterator
    assert(m.size() == 5);

    assert(m.erase(3) == 2);                   // erase(key) removes every pair with that key and returns the count
    assert(m.erase(999) == 0);                 // a missing key is fine
    m.erase(m.find(1));                        // erase(iterator) removes exactly one pair
    assert(m.count(1) == 1);
    // m.erase(m.end()) and m.erase(m.find(x)) with x absent are UB: erase(end()) is invalid

    auto range = m.equal_range(1);
    m.erase(range.first, range.second);        // range erase [first, last): the equal keys are adjacent
    assert(m.size() == 1 && m.count(2) == 1);

    m.emplace(4, "f");
    for (auto cur = m.begin(); cur != m.end();) {   // erase while iterating: always reassign from erase()
        if (cur->first == 4) cur = m.erase(cur);
        else ++cur;
    }
    assert(m.size() == 1 && m.begin()->second == "c");

    std::string& ref = m.begin()->second;
    for (int i = 100; i < 1100; ++i) m.emplace(i, "v");  // many inserts force rehashes: iterators are invalidated, references are not
    assert(m.size() == 1001 && ref == "c");

    std::unordered_multimap<int, std::string> a{{1, "p"}}, b{{2, "q"}, {3, "r"}};
    a.swap(b);                                 // swaps the tables, hashers and equality predicates
    assert(a.size() == 2 && b.size() == 1);
    b.clear();
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::unordered_multimap<int, int> x{{1, 1}, {1, 2}}, y{{9, 9}};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.count(9) == 1 && y.size() == 2);
}
```

## 6. Lookup

Average O(1 + k) for k matches, worst O(n). There is no `lower_bound` or `upper_bound`, and the order of the values for one key is unspecified. `equal_range` is the way to visit all values of one key.

```cpp
void lookup()
{
    std::unordered_multimap<int, int> m{{1, 10}, {1, 20}, {2, 30}};

    auto it = m.find(1);                       // an iterator to one of the matches (not specified which)
    assert(it != m.end() && it->first == 1);
    assert(m.find(5) == m.end());              // a missing key returns end(): compare before dereferencing

    assert(m.count(1) == 2 && m.count(5) == 0);
    // C++20: m.contains(1)

    auto range = m.equal_range(1);             // all pairs with the key are adjacent
    int sum = 0;
    for (auto cur = range.first; cur != range.second; ++cur) sum += cur->second;
    assert(sum == 30 && std::distance(range.first, range.second) == 2);

    auto none = m.equal_range(5);              // (end, end) for a missing key
    assert(none.first == m.end() && none.second == m.end());
}
```

## 7. Hash policy

The table is an array of buckets; each key goes to bucket `hash(key) % bucket_count()`. `load_factor() = size() / bucket_count()`. When an insert would push it above `max_load_factor()` (1.0 by default) the table rehashes to more buckets.

**Reserve before a bulk insert.** Without `reserve(n)` the table rehashes repeatedly as it grows, and every rehash re-links all nodes. Call `reserve(n)` once when the final size is known.

**Hash hardening.** libstdc++ and libc++ hash an integer as itself, so the bucket is simply `x % bucket_count()`. The bucket counts follow a fixed sequence (primes in libstdc++), so an adversarial test on Codeforces can send keys that all share one bucket and turn every operation into O(n). Fix: pass a hash that mixes the bits (`SplitMix64`) and add a per-run random seed, so the bucket of a key cannot be predicted. Each of these needs the hash as the second (set) or third (map) template argument. Alternatives: a sorted `std::map`, or a sorted `vector` with binary search.

```cpp
struct SplitMix64 {                            // well-mixed hash for integer keys
    std::size_t operator()(std::uint64_t x) const {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return static_cast<std::size_t>(x ^ (x >> 31));
    }
};

struct RandomizedHash {                        // SplitMix64 with a per-run seed: an attacker cannot predict the buckets
    std::size_t operator()(std::uint64_t x) const {
        static const std::uint64_t seed =
            static_cast<std::uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
        return SplitMix64()(x + seed);
    }
};

void hash_policy()
{
    std::unordered_multimap<int, int> m;
    assert(m.max_load_factor() == 1.0f);       // default: rehash when size() would exceed bucket_count()

    m.reserve(100);                            // one allocation, no rehash while the 100 pairs go in
    std::size_t buckets = m.bucket_count();
    assert(buckets >= 100);
    for (int i = 0; i < 100; ++i) m.emplace(i % 10, i);  // many values per key: they all share a bucket, so a chain per key grows
    assert(m.bucket_count() == buckets);       // no rehash: the load factor counts elements, not distinct keys
    assert(m.load_factor() <= m.max_load_factor());

    std::unordered_multimap<std::uint64_t, int, RandomizedHash> hardened;  // unpredictable buckets, safe against crafted keys
    hardened.reserve(1 << 10);
    for (std::uint64_t i = 1; i <= 100; ++i) hardened.emplace(i * 1000003ULL, 1);
    assert(hardened.size() == 100);
}
```

## Applications
