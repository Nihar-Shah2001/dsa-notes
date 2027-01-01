---
family: "[[Unordered Associative Containers]]"
header: "<unordered_map>"
tags:
  - stl
  - unordered_map
---
# unordered_map

- The `std::unordered_map` class is an [associative container](https://en.cppreference.com/w/cpp/container/unordered_map "cpp/container/unordered_map") that stores unique keys, each with a mapped value, in no particular order. Search, insertion and removal are O(1) on average and O(n) in the worst case.
- Implementation: a hash table with separate chaining. An array of buckets, each holding a singly linked chain of nodes, where each node holds a `std::pair<const Key, T>`. A key goes to bucket `hash(key) % bucket_count()`. When the load factor passes `max_load_factor()` the table allocates more buckets and re-links every node (a rehash). Nodes never move, so references survive a rehash but iterators do not.

Family: [[Unordered Associative Containers]]. For duplicate keys see unordered_multimap. For sorted keys see map.

## Functions and their Complexity

Average cases assume a good hash function. The worst case happens when many keys land in one bucket.

| Function                                                                             | Time                                                                                                                  |
| ------------------------------------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------------- |
| default constructor                                                                  | O(1)                                                                                                                  |
| range, `initializer_list` constructors                                               | O(n) average, O(n²) worst                                                                                             |
| move constructor                                                                     | O(1)                                                                                                                  |
| `operator[]`, `at`                                                                   | O(1) average, O(n) worst (`operator[]` inserts a default value when the key is missing)                               |
| `begin`, `end`                                                                       | O(1)                                                                                                                  |
| `empty`, `size`                                                                      | O(1)                                                                                                                  |
| `find`, `count`, `contains` (C++20), `equal_range`                                   | O(1) average, O(n) worst (a long collision chain)                                                                     |
| `insert`, `emplace`, `try_emplace`, `insert_or_assign` (one element) | O(1) average, O(n) worst (an insert that triggers a rehash costs O(n), spread over the inserts that filled the table) |
| `insert` (range of k elements)                                                       | O(k) average, O(k(n + k)) worst                                                                                       |
| `erase(key)`                                                                         | O(1) average, O(n) worst                                                                                              |
| `erase(iterator)`                                                                    | O(1) average, O(n) worst                                                                                              |
| `erase(first, last)`                                                                 | O(k) average, k is the number erased                                                                                  |
| `clear`                                                                              | O(n)                                                                                                                  |
| `swap` (member and `std::swap`)                                                      | O(1)                                                                                                                  |
| `reserve`                                                                  | O(n) average, O(n²) worst (every element is re-bucketed)                                                              |
| `bucket_count`, `load_factor`, `max_load_factor`                                     | O(1)                                                                                                                  |

## Iterator and Reference Invalidation

| Operation                           | Iterators                                                     | References and pointers                          | Condition |
| ----------------------------------- | ------------------------------------------------------------- | ------------------------------------------------ | --------- |
| `insert`, `emplace`, `try_emplace`, `insert_or_assign`, `operator[]` | all invalid if it triggers a rehash, otherwise none           | none (nodes never move, even across a rehash)    | rehash when `size()` would exceed `max_load_factor() * bucket_count()` |
| `erase`                             | only the erased elements                                      | only the erased elements                         | always    |
| `clear`                             | all                                                           | all                                              | always    |
| `reserve`                 | all                                                           | none                                             | always (a request that does not grow the table may do nothing) |
| `swap`                              | stay valid but belong to the other container (`end()` does not) | stay valid, point into the other container     | always    |

## Header

```cpp
#include <unordered_map>
#include <cassert>    // assert, used by the demos only
#include <string>     // key type in the demos
#include <vector>     // source of the range constructor
#include <stdexcept>  // std::out_of_range
#include <cstddef>    // std::size_t
#include <cstdint>    // std::uint64_t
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

void initialization()
{
    std::unordered_map<std::string, int> m1;
    assert(m1.empty());
    std::unordered_map<std::string, int> m3{{"b", 2}, {"a", 1}, {"a", 9}};  // for a repeated key the first one wins; iteration order is unspecified
    assert(m3.size() == 2 && m3.at("a") == 1);

    std::vector<std::pair<std::string, int>> v{{"x", 1}, {"y", 2}};
    std::unordered_map<std::string, int> m4(v.begin(), v.end());  // iterator range of pairs
    assert(m4.size() == 2);

    std::unordered_map<std::uint64_t, int, SplitMix64> m5;  // custom hash: libstdc++ hashes integers as themselves, so adversarial inputs can force collisions
    m5[1] = 1;
    assert(m5.count(1) == 1);
    // A pair key needs a custom hash too (see unordered_set); std::hash has no pair specialization.

    std::unordered_map<std::string, int> m6(m3);   // copy
    std::unordered_map<std::string, int> m7(std::move(m6));  // m6 is moved-from: valid but unspecified, reassign before reuse
    m6 = std::unordered_map<std::string, int>();
    assert(m6.empty() && m7 == m3);
}
```

## 2. Element access

```cpp
void element_access()
{
    std::unordered_map<std::string, int> m{{"a", 1}, {"b", 2}};

    assert(m["a"] == 1);                       // operator[] returns T&; T must be default constructible
    m["c"] = 3;                                // a missing key is inserted with a default value, then assigned
    assert(m.size() == 3);
    assert(m["zzz"] == 0 && m.size() == 4);    // even a read through operator[] inserts the key: use find() or contains() to test

    assert(m.at("b") == 2);                    // at() never inserts
    bool threw = false;
    try { (void)m.at("missing"); }             // at() throws std::out_of_range for a missing key
    catch (const std::out_of_range&) { threw = true; }
    assert(threw && m.size() == 4);

    assert(!m.empty());                        // precondition: dereferencing begin() == end() on an empty map is UB
    // begin() is an arbitrary pair: the order is unspecified, and there is no rbegin()

    m.at("a") = 10;                            // the mapped value is editable
    // m.begin()->first = "q";                 // does not compile: the key is const

    int sum = 0;
    for (const auto& [key, value] : m) sum += value;  // C++17 structured bindings, unspecified order
    assert(sum == 10 + 2 + 3 + 0);

}
```

## 3. Capacity

```cpp
void capacity()
{
    std::unordered_map<std::string, int> m{{"a", 1}, {"b", 2}};
    assert(!m.empty());
    assert(m.size() == 2);

    std::unordered_map<std::string, int> e;
    assert(e.empty() && e.size() == 0);        // an empty map is a valid state
    assert(e.size() - 1 > 1000000);            // size_type is unsigned: size() - 1 wraps around, not -1
    // Bucket_count() and load_factor() are in section 7.
}
```

## 4. Modifiers

```cpp
void modifiers()
{
    std::unordered_map<std::string, int> m;
    auto r1 = m.insert({"a", 1});              // returns pair<iterator, bool>
    assert(r1.second && r1.first->second == 1);
    auto r2 = m.insert({"a", 99});             // key exists: nothing is overwritten, bool is false
    assert(!r2.second && m.at("a") == 1);

    auto r3 = m.insert_or_assign("a", 2);      // C++17: overwrites an existing value, bool is false when the key existed
    assert(!r3.second && m.at("a") == 2);
    auto r4 = m.insert_or_assign("b", 3);
    assert(r4.second && m.at("b") == 3);

    auto r5 = m.try_emplace("c", 4);           // C++17: constructs the value only if the key is absent
    assert(r5.second && m.at("c") == 4);
    auto r6 = m.try_emplace("c", 5);           // key exists: the arguments are not consumed, nothing changes
    assert(!r6.second && m.at("c") == 4);

    auto r7 = m.emplace("d", 6);               // constructs the pair in place, returns pair<iterator, bool>
    assert(r7.second);
    m.insert({{"f", 8}, {"g", 9}});            // initializer_list
    assert(m.size() == 6);

    assert(m.erase("g") == 1);                 // erase(key) returns how many were removed
    assert(m.erase("zz") == 0);                // a missing key is fine
    m.erase(m.find("f"));                      // erase(iterator) returns the next iterator, in unspecified order
    assert(m.count("f") == 0);
    // m.erase(m.end()) and m.erase(m.find(x)) with x absent are UB: erase(end()) is invalid

    m.emplace("e", 7);
    for (auto cur = m.begin(); cur != m.end();) {   // erase while iterating: always reassign from erase()
        if (cur->second % 2 == 0) cur = m.erase(cur);
        else ++cur;
    }
    assert(m.size() == 2 && m.count("b") == 1 && m.count("e") == 1);   // the even values (a, c, d) are gone

    int& ref = m.at("e");
    for (int i = 0; i < 1000; ++i) m.emplace("k" + std::to_string(i), i);  // many inserts force rehashes: iterators are invalidated, references are not
    assert(&ref == &m.at("e") && ref == 7 && m.size() == 1002);

    std::unordered_map<std::string, int> a{{"p", 1}}, b{{"q", 2}, {"r", 3}};
    a.swap(b);                                 // swaps the tables, hashers and equality predicates
    assert(a.size() == 2 && b.size() == 1);
    b.clear();                                 // removes the elements, bucket_count() is unchanged
    assert(b.empty());
}
```

## 5. Non-member functions

```cpp
void non_member_functions()
{
    std::unordered_map<int, int> x{{1, 1}, {2, 2}}, y{{9, 9}};
    

    std::swap(x, y);                           // same O(1) as the member swap: handy for rolling DP states
    assert(x.size() == 1 && x.count(9) == 1 && y.size() == 2);
}
```

## 6. Lookup

Average O(1), worst O(n). There is no `lower_bound` or `upper_bound`: the keys are not ordered, so floor and ceiling queries need map.

```cpp
void lookup()
{
    std::unordered_map<int, int> m{{10, 1}, {20, 2}, {30, 3}};

    auto it = m.find(20);
    assert(it != m.end() && it->second == 2);
    assert(m.find(25) == m.end());             // a missing key returns end(): compare before dereferencing

    assert(m.count(20) == 1 && m.count(25) == 0);  // for a map count is 0 or 1
    // C++20: m.contains(20)

    std::unordered_map<char, int> freq;        // frequency counting: operator[] value-initializes the counter to 0
    for (char c : std::string("banana")) ++freq[c];
    assert(freq['a'] == 3 && freq['n'] == 2 && freq['b'] == 1);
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
    std::unordered_map<int, int> m;
    assert(m.max_load_factor() == 1.0f);       // default: rehash when size() would exceed bucket_count()

    m.reserve(100);                            // one allocation, no rehash while the 100 keys go in
    std::size_t buckets = m.bucket_count();
    assert(buckets >= 100);
    for (int i = 0; i < 100; ++i) m[i] = i;
    assert(m.bucket_count() == buckets);       // no rehash happened
    assert(m.load_factor() <= m.max_load_factor());
    std::unordered_map<std::uint64_t, int, RandomizedHash> hardened;  // unpredictable buckets, safe against crafted keys
    hardened.reserve(1 << 10);
    for (std::uint64_t i = 1; i <= 100; ++i) hardened[i * 1000003ULL] = 1;
    assert(hardened.size() == 100);
}
```

## Applications

- [[Word Pattern]]: `unordered_map<string_view, int>` of the last position of each word. `operator[]` inserts `0` for a new word, which is exactly the "not seen" value.
- [[Two Sum]]: `unordered_map<int, int>` from a value to its index, with `reserve(n)` before the loop and `emplace` after the lookup so an element is never paired with itself.
- [[Contains Duplicate II]]: first version stored the last index of each value; the saved solution needs only a set, so space is `O(min(n, k))` instead of `O(n)`.
- [[Copy List with Random Pointer]]: a map `Node* -> Node*` from each original node to its copy, filled while copying and read to set `random`. The saved solution avoids it by weaving the copies into the list, for `O(1)` extra space.
