---
family: "[[Unordered Associative Containers]]"
header: "<unordered_set>"
tags:
  - stl
  - unordered_set
---
# unordered_set

- The `std::unordered_set` class is an [associative container](https://en.cppreference.com/w/cpp/container/unordered_set "cpp/container/unordered_set") that stores unique keys in no particular order. Search, insertion and removal are O(1) on average and O(n) in the worst case.
- Implementation: a hash table with separate chaining. An array of buckets, each holding a singly linked chain of nodes; a key goes to bucket `hash(key) % bucket_count()`. When the load factor passes `max_load_factor()` the table allocates more buckets and re-links every node (a rehash). Nodes never move, so references survive a rehash but iterators do not.

Family: [[Unordered Associative Containers]]. For duplicate keys see unordered_multiset. For ordered keys see set.

## Functions and their Complexity

Average cases assume a good hash function. The worst case happens when many keys land in one bucket.

| Function                                                   | Time                                                                                                                  |
| ---------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------- |
| default constructor                                        | O(1)                                                                                                                  |
| range, `initializer_list` constructors                     | O(n) average, O(n²) worst                                                                                             |
| move constructor                                           | O(1)                                                                                                                  |
| `begin`, `end`                                             | O(1)                                                                                                                  |
| `empty`, `size`                                            | O(1)                                                                                                                  |
| `find`, `count`, `contains` (C++20), `equal_range`         | O(1) average, O(n) worst (a long collision chain)                                                                     |
| `insert`, `emplace` (one element)          | O(1) average, O(n) worst (an insert that triggers a rehash costs O(n), spread over the inserts that filled the table) |
| `insert` (range of k elements)                             | O(k) average, O(k(n + k)) worst                                                                                       |
| `erase(key)`                                               | O(1) average, O(n) worst                                                                                              |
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
#include <cstdint>    // std::uint64_t, std::uint32_t
#include <chrono>     // std::chrono::steady_clock, used by the randomized hash
#include <utility>    // std::pair, std::move, std::swap
```

## 1. Initialization and Declaration

```cpp
struct SplitMix64 {                            // well-mixed hash for integer keys
    std::size_t operator()(std::uint64_t x) const {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return static_cast<std::size_t>(x ^ (x >> 31));
    }
};

struct PairHash {                              // std::hash has no specialization for std::pair
    std::size_t operator()(const std::pair<int, int>& p) const {
        std::uint64_t packed = (static_cast<std::uint64_t>(static_cast<std::uint32_t>(p.first)) << 32)
                             | static_cast<std::uint32_t>(p.second);
        return SplitMix64()(packed);
    }
};

void initialization()
{
    std::unordered_set<int> s1;
    assert(s1.empty());
    std::unordered_set<int> s3{3, 1, 2, 3};    // duplicates dropped; iteration order is unspecified
    assert(s3.size() == 3);

    std::vector<int> v{5, 1, 4, 1};
    std::unordered_set<int> s4(v.begin(), v.end());  // iterator range
    assert(s4.size() == 3);

    std::unordered_set<std::uint64_t, SplitMix64> s5;  // custom hash: libstdc++ hashes integers as themselves, so adversarial inputs can force collisions
    s5.insert(1);
    assert(s5.count(1) == 1);

    std::unordered_set<std::pair<int, int>, PairHash> s6{{1, 2}, {1, 2}, {2, 1}};  // pair keys need a hash; a missing one is a compile error
    assert(s6.size() == 2);

    std::unordered_set<int> s7(s3);            // copy
    std::unordered_set<int> s8(std::move(s7)); // s7 is moved-from: valid but unspecified, reassign before reuse
    s7 = std::unordered_set<int>();
    assert(s7.empty() && s8 == s3);
}
```

## 2. Element access

An `unordered_set` has no `operator[]`, `at`, `front`, `back` or reverse iterators. Elements are reached by iterating in an unspecified order; lookup by key is in section 6.

```cpp
void element_access()
{
    std::unordered_set<int> s{10, 20, 30};

    assert(!s.empty());                        // precondition: dereferencing begin() == end() on an empty set is UB
    int any = *s.begin();                      // an arbitrary element: do not rely on which one
    assert(any == 10 || any == 20 || any == 30);

    int sum = 0;
    for (int x : s) sum += x;                  // visits every element once, in unspecified order
    assert(sum == 60);

    // *s.begin() = 5;                         // does not compile: elements are const, changing a key would break its bucket
    // To change a key: erase it and insert the new one,.

}
```

## 3. Capacity

```cpp
void capacity()
{
    std::unordered_set<int> s{10, 20, 30};
    assert(!s.empty());
    assert(s.size() == 3);

    std::unordered_set<int> e;
    assert(e.empty() && e.size() == 0);        // an empty set is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
    // Bucket_count() and load_factor() are in section 7.
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::unordered_set<int> s;
    auto r1 = s.insert(20);                    // returns pair<iterator, bool>
    assert(r1.second && *r1.first == 20);
    auto r2 = s.insert(20);                    // duplicate: nothing changes, bool is false, iterator points to the existing key
    assert(!r2.second && r2.first == r1.first && s.size() == 1);

    s.insert({10, 30, 40});                    // initializer_list
    std::vector<int> v{50, 50, 60};
    s.insert(v.begin(), v.end());              // range insert, duplicates skipped
    assert(s.size() == 6);

    auto r3 = s.emplace(70);                   // constructs in place, returns pair<iterator, bool>
    assert(r3.second);

    assert(s.erase(70) == 1);                  // erase(key) returns how many were removed
    assert(s.erase(999) == 0);                 // a missing key is fine
    s.erase(s.find(60));                       // erase(iterator) returns the next iterator, in unspecified order
    assert(s.count(60) == 0);
    // s.erase(s.end()) and s.erase(s.find(x)) with x absent are UB: erase(end()) is invalid

    for (auto cur = s.begin(); cur != s.end();) {   // erase while iterating: always reassign from erase()
        if (*cur % 20 == 0) cur = s.erase(cur);
        else ++cur;
    }
    assert((s == std::unordered_set<int>{10, 30, 50}));

    const int& ref = *s.find(30);
    for (int i = 1000; i < 2000; ++i) s.insert(i);  // many inserts force rehashes: iterators are invalidated, references are not
    assert(ref == 30 && s.size() == 1003);

    std::unordered_set<int> a{1, 2}, b{9};
    a.swap(b);                                 // swaps the tables, hashers and equality predicates
    assert(a.size() == 1 && *a.begin() == 9 && b.size() == 2);
    b.clear();                                 // removes the elements, bucket_count() is unchanged
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::unordered_set<int> x{1, 2}, y{9};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.count(9) == 1 && y.size() == 2);
}
```

## 6. Lookup

Average O(1), worst O(n). There is no `lower_bound` or `upper_bound`: the elements are not ordered.

```cpp
void lookup()
{
    std::unordered_set<int> s{10, 20, 30, 40};

    auto it = s.find(20);
    assert(it != s.end() && *it == 20);
    assert(s.find(25) == s.end());             // a missing key returns end(): compare before dereferencing

    assert(s.count(20) == 1 && s.count(25) == 0);  // for a set count is 0 or 1
    // C++20: s.contains(20)

    auto range = s.equal_range(20);            // one element for a present key
    assert(std::distance(range.first, range.second) == 1);
    auto none = s.equal_range(25);             // (end, end) for a missing key
    assert(none.first == s.end() && none.second == s.end());
}
```

## 7. Hash policy

The table is an array of buckets; each key goes to bucket `hash(key) % bucket_count()`. `load_factor() = size() / bucket_count()`. When an insert would push it above `max_load_factor()` (1.0 by default) the table rehashes to more buckets.

**Reserve before a bulk insert.** Without `reserve(n)` the table rehashes repeatedly as it grows, and every rehash re-links all nodes. Call `reserve(n)` once when the final size is known.

**Hash hardening.** libstdc++ and libc++ hash an integer as itself, so the bucket is simply `x % bucket_count()`. The bucket counts follow a fixed sequence (primes in libstdc++), so an adversarial test on Codeforces can send keys that all share one bucket and turn every operation into O(n). Fix: pass a hash that mixes the bits (`SplitMix64`) and add a per-run random seed, so the bucket of a key cannot be predicted. Each of these needs the hash as the second (set) or third (map) template argument. Alternatives: a sorted `std::map`, or a sorted `vector` with binary search.

```cpp
struct RandomizedHash {                        // SplitMix64 with a per-run seed: an attacker cannot predict the buckets
    std::size_t operator()(std::uint64_t x) const {
        static const std::uint64_t seed =
            static_cast<std::uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
        return SplitMix64()(x + seed);
    }
};

void hash_policy()
{
    std::unordered_set<int> s;
    assert(s.max_load_factor() == 1.0f);       // default: rehash when size() would exceed bucket_count()

    s.reserve(100);                            // one allocation, no rehash while the 100 keys go in
    std::size_t buckets = s.bucket_count();
    assert(buckets >= 100);
    for (int i = 0; i < 100; ++i) s.insert(i);
    assert(s.bucket_count() == buckets);       // no rehash happened
    assert(s.load_factor() <= s.max_load_factor());
    std::unordered_set<std::uint64_t, RandomizedHash> hardened;  // unpredictable buckets, safe against crafted keys
    hardened.reserve(1 << 10);
    for (std::uint64_t i = 1; i <= 100; ++i) hardened.insert(i * 1000003ULL);
    assert(hardened.size() == 100);
}
```

## Applications

- [[Contains Duplicate II]]: a sliding window of the last `k` values; `insert(x).second` tests membership and inserts in one lookup, and `erase(nums[i-k-1])` drops the value that left the window.
- [[Longest Consecutive Sequence]]: `count(x - 1)` and `count(end)` are the `O(1)` membership tests; loop over the set itself so duplicates are not walked twice.
