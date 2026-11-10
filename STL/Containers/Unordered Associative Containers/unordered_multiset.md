---
family: "[[Unordered Associative Containers]]"
header: "<unordered_set>"
tags:
  - stl
  - unordered_multiset
---
# unordered_multiset

- The `std::unordered_multiset` class is an [associative container](https://en.cppreference.com/w/cpp/container/unordered_multiset "cpp/container/unordered_multiset") that stores keys in no particular order like unordered_set, but allows several elements with equivalent keys. Search, insertion and removal are O(1) on average and O(n) in the worst case.
- Implementation: the same hash table with separate chaining as `unordered_set`, with no uniqueness check on insert. Equal keys hash to the same bucket and are kept adjacent in the chain, which is what makes `equal_range` return one contiguous run.

Family: [[Unordered Associative Containers]]. Header: `<unordered_set>` (there is no `<unordered_multiset>`). For unique keys see unordered_set.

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
#include <unordered_set>
#include <cassert>    // assert, used by the demos only
#include <vector>     // source of the range constructor and range insert
#include <iterator>   // std::distance
#include <cstddef>    // std::size_t
#include <cstdint>    // std::uint64_t
#include <chrono>     // std::chrono::steady_clock, used by the randomized hash
#include <utility>    // std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
void initialization()
{
    std::unordered_multiset<int> s1;
    assert(s1.empty());
    std::unordered_multiset<int> s3{3, 1, 2, 3, 3};  // duplicates kept; iteration order is unspecified
    assert(s3.size() == 5 && s3.count(3) == 3);

    std::vector<int> v{5, 1, 4, 1};
    std::unordered_multiset<int> s4(v.begin(), v.end());  // iterator range
    assert(s4.size() == 4);
    // A custom hash (see unordered_set) is passed as the second template argument.

    std::unordered_multiset<int> s5(s3);       // copy
    std::unordered_multiset<int> s6(std::move(s5));  // s5 is moved-from: valid but unspecified, reassign before reuse
    s5 = std::unordered_multiset<int>();
    assert(s5.empty() && s6 == s3);
}
```

## 2. Element access

An `unordered_multiset` has no `operator[]`, `at`, `front` or `back`. Elements are reached by iterating in an unspecified order; lookup by key is in section 6.

```cpp
void element_access()
{
    std::unordered_multiset<int> s{10, 20, 20, 30};

    assert(!s.empty());                        // precondition: dereferencing begin() == end() on an empty multiset is UB
    int any = *s.begin();                      // an arbitrary element: do not rely on which one
    assert(any == 10 || any == 20 || any == 30);

    int sum = 0;
    for (int x : s) sum += x;                  // visits every element once (duplicates included), in unspecified order
    assert(sum == 80);

    // *s.begin() = 5;                         // does not compile: elements are const, changing a key would break its bucket
}
```

## 3. Capacity

```cpp
void capacity()
{
    std::unordered_multiset<int> s{10, 20, 20};
    assert(!s.empty());
    assert(s.size() == 3);                     // size counts every duplicate

    std::unordered_multiset<int> e;
    assert(e.empty() && e.size() == 0);        // an empty multiset is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
    // Bucket_count() and load_factor() work as in unordered_set.
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::unordered_multiset<int> s;
    auto it1 = s.insert(20);                   // always succeeds, returns only an iterator
    auto it2 = s.insert(20);
    assert(it1 != it2 && s.count(20) == 2);

    s.insert({10, 20, 30});                    // initializer_list
    std::vector<int> v{30, 30};
    s.insert(v.begin(), v.end());              // range insert, duplicates kept
    s.emplace(40);                             // constructs in place, returns an iterator
    assert(s.size() == 8 && s.count(20) == 3 && s.count(30) == 3);

    assert(s.erase(20) == 3);                  // erase(key) removes every equal element and returns the count
    assert(s.erase(999) == 0);                 // a missing key is fine
    s.erase(s.find(30));                       // erase(iterator) removes exactly one element
    assert(s.count(30) == 2);
    // s.erase(s.end()) and s.erase(s.find(x)) with x absent are UB: erase(end()) is invalid

    auto range = s.equal_range(30);
    s.erase(range.first, range.second);        // range erase [first, last): the equal elements are adjacent
    assert((s == std::unordered_multiset<int>{10, 40}));

    for (auto cur = s.begin(); cur != s.end();) {   // erase while iterating: always reassign from erase()
        if (*cur >= 40) cur = s.erase(cur);
        else ++cur;
    }
    assert((s == std::unordered_multiset<int>{10}));

    const int& ref = *s.find(10);
    for (int i = 1000; i < 2000; ++i) s.insert(i);  // many inserts force rehashes: iterators are invalidated, references are not
    assert(ref == 10 && s.size() == 1001);

    std::unordered_multiset<int> a{1, 2}, b{9, 9, 9};
    a.swap(b);                                 // swaps the tables, hashers and equality predicates
    assert(a.size() == 3 && b.size() == 2);
    b.clear();
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::unordered_multiset<int> x{1, 2, 2}, y{9};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.count(9) == 1 && y.size() == 3);
}
```

## 6. Lookup

Average O(1), worst O(n). There is no `lower_bound` or `upper_bound`: the elements are not ordered.

```cpp
void lookup()
{
    std::unordered_multiset<int> s{10, 20, 20, 20, 30};

    auto it = s.find(20);                      // an iterator to one of the matches (not specified which)
    assert(it != s.end() && *it == 20);
    assert(s.find(25) == s.end());             // a missing key returns end(): compare before dereferencing

    assert(s.count(20) == 3 && s.count(25) == 0);
    // C++20: s.contains(20)

    auto range = s.equal_range(20);            // all matches are adjacent
    assert(std::distance(range.first, range.second) == 3);
    auto none = s.equal_range(25);             // (end, end) for a missing key
    assert(none.first == s.end() && none.second == s.end());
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
    std::unordered_multiset<int> s;
    assert(s.max_load_factor() == 1.0f);       // default: rehash when size() would exceed bucket_count()

    s.reserve(100);                            // one allocation, no rehash while the 100 elements go in
    std::size_t buckets = s.bucket_count();
    assert(buckets >= 100);
    for (int i = 0; i < 100; ++i) s.insert(i % 10);  // many duplicates: they all share a bucket, so a chain per key grows
    assert(s.bucket_count() == buckets);       // no rehash: the load factor counts elements, not distinct keys
    assert(s.load_factor() <= s.max_load_factor());

    std::unordered_multiset<std::uint64_t, RandomizedHash> hardened;  // unpredictable buckets, safe against crafted keys
    hardened.reserve(1 << 10);
    for (std::uint64_t i = 1; i <= 100; ++i) hardened.insert(i * 1000003ULL);
    assert(hardened.size() == 100);
}
```

## Applications
