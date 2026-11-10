---
Pattern: Frequency counting with a fixed-size array
topics: "[[Patterns/Strings/Strings|Strings]]"
subtopic:
level: Easy
prerequisites:
related_concepts:
  - "[[array]]"
  - "[[string]]"
next_concept:
created: 2026-11-07
updated: 2026-11-07
tags:
  - string
  - hashing
  - frequency-count
---
# Problem Statement

Given two strings, decide whether the first one can be built using letters taken from the second one, where each letter of the second string can be used at most once.

> **Input:** two strings `ransomNote` and `magazine`.
> **Output:** `true` if `ransomNote` can be built from the letters of `magazine`, otherwise `false`.

> [!Example] Example
>Input: `ransomNote = "aa"`, `magazine = "aab"`
>Output: `true`
>Explanation: `magazine` has two `a`s, which is all `ransomNote` needs. The extra `b` stays unused. With `magazine = "ab"` the answer is `false`, because there is only one `a`.

## Clarifying questions to ask
1. Does the order of the letters matter? (No, only how many of each letter. Letters are not cut out in sequence.)
2. May the magazine contain letters the note does not need? (Yes, extra letters are fine.)
3. Can a letter of the magazine be used twice? (No, each at most once.)
4. Which characters can appear? (Lowercase English letters, so 26 possible values.)

> [!check] Constraints
> - `1 <= ransomNote.length, magazine.length <= 10^5`
> - both strings contain only lowercase English letters
>
> Reading both strings once is `O(n + m)`, about `2 * 10^5` steps. The nested approach (for each note letter, search the magazine) is `O(n * m)`, up to `10^10`, which is too slow.

# Optimal Approach: One 26-slot counter, consume while reading

> [!Info] Algorithm
> 1. If `ransomNote` is longer than `magazine`, return `false` (not enough letters in total).
> 2. Count the letters of `magazine` in an array `count[26]`, using `c - 'a'` as the index.
> 3. For each letter `c` of `ransomNote`, decrement `count[c - 'a']`. If it becomes negative, the magazine has run out of that letter: return `false`.
> 4. If every letter was consumed, return `true`.

> [!NOTE] Corretness Explanation
> **Invariant.** After the counting pass, `count[x]` is the number of copies of letter `x` in `magazine`. While reading the note, `count[x]` is the number of copies of `x` still unused: the magazine count minus the copies of `x` the note has taken so far.
> - **If it returns `false`:** some `count[x]` went to `-1`, so the note has taken more copies of `x` than the magazine holds. No assignment of letters can work, so `false` is right.
> - **If it returns `true`:** no counter ever went negative, so for every letter `x` the note takes at most `count_magazine[x]` copies. Each copy comes from a different magazine letter, so the note can be built.
>
> **Why the length check is safe.** If `n > m`, the note needs more letters than the magazine has, so it fails for any content. It is a shortcut, not needed for correctness.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When I see "can A be built from the letters of B" or "are these two strings rearrangements of each other", where order does not matter and the alphabet is small and fixed, I should think of counting the letters in a fixed-size array indexed by `c - 'a'`.
> Checklist:
> 1. Does only the number of each character matter, not the order?
> 2. Is the alphabet small and known (26 lowercase letters), so an array can replace a hash map?
> 3. Is it a "supply versus demand" check? Count the supply, then spend it, and stop at the first overdraft.

## Code:
```c++
class Solution {
public:
    bool canConstruct(const string& ransomNote, const string& magazine) {
        if (ransomNote.size() > magazine.size()) return false;

        array<int, 26> count{};                  // letters still available, all zero
        for (char c : magazine) ++count[c - 'a'];
        for (char c : ransomNote)
            if (--count[c - 'a'] < 0) return false;   // used more copies than the magazine has
        return true;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)`: one array of 26 ints, independent of the input size.
> Time Complexity: `O(n + m)`: one pass over each string. This is optimal, since every character must be read.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Note longer than the magazine (`"aaa"`, `"aa"`) | The length shortcut returns `false` before any counting. |
> | Equal strings (`"abc"`, `"abc"`) | Every counter ends at exactly `0`, which is not negative, so `true`. |
> | Right letters, too few copies (`"aa"`, `"ab"`) | Only the count catches this. Checking "is each letter present" is not enough. |
> | Magazine has extra letters (`"aa"`, `"aab"`) | Extras are ignored. Comparing the two counts for equality gives the wrong answer here. |
> | Note shorter, with a letter missing entirely (`"b"`, `"aaa"`) | The counter for `b` goes from `0` to `-1`. |

## Dry Run:
> [!Example] Example
> **Input:** `ransomNote = "aa"`, `magazine = "aab"`
>
> After counting the magazine: `count[a] = 2`, `count[b] = 1`.
>
> | Note letter | `count` after decrement | Negative? |
> |---|---|---|
> | `a` | `a: 1, b: 1` | no |
> | `a` | `a: 0, b: 1` | no |
>
> **Output:** `true`
>
> **Input:** `ransomNote = "aa"`, `magazine = "ab"`: counting gives `a: 1, b: 1`. The first `a` leaves `a: 0`. The second `a` makes `a: -1`, so it returns `false`.

## Possible Mistakes
- Comparing two frequency `map`s with `==`. It tests that the counts are identical, so `"aa"` against `"aab"` (`{a:2}` against `{a:2, b:1}`) gives `false`. The requirement is "note count `<=` magazine count" for each letter.
- Indexing the array with the character itself (`arr[c]`). `'a'` is 97, so this writes outside a 26-element array: undefined behavior. Use `c - 'a'`.
- Reading `string2[key]` on a `std::map` for a missing key inserts it. It is harmless here, but it is a write hidden in a check.
- Writing `std::array<int, 26> arr;` without `{}` leaves the counters uninitialized. Use `{}`. Braces do not fill with a non-zero value: `{2}` sets only the first element.
- Using `int i < ransomNote.size()` triggers a signed/unsigned comparison warning. A range-for avoids the index.

> [!Bug] Brute Force
> For every letter of `ransomNote`, search the magazine for an unused copy and cross it out: `O(n * m)`.
>
> Counting both strings in `std::map<char, int>` and comparing per letter is `O(n + m)` times the `log k` of the map (`k` distinct letters), with heap allocation per node. Two `std::array<int, 26>` remove the `log k` and the allocations. One array with consume-and-check halves the memory, drops the 26-iteration comparison loop and returns early.

# Related Problems/ Variants
- [x] [Ransom Note - LeetCode](https://leetcode.com/problems/ransom-note/)
- [x] [Valid Anagram - LeetCode](https://leetcode.com/problems/valid-anagram/)
- [ ] [Find the Difference - LeetCode](https://leetcode.com/problems/find-the-difference/)
- [ ] [Group Anagrams - LeetCode](https://leetcode.com/problems/group-anagrams/)
- [ ] [Isomorphic Strings - LeetCode](https://leetcode.com/problems/isomorphic-strings/)

Container notes: [[array]], [[string]]
