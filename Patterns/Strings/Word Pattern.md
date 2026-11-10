---
Pattern: Last-occurrence matching for a one-to-one mapping
topics: "[[Patterns/Strings/Strings|Strings]]"
subtopic:
level: Easy
prerequisites:
related_concepts:
  - "[[array]]"
  - "[[string_view]]"
  - "[[unordered_map]]"
next_concept:
created: 2026-11-07
updated: 2026-11-07
tags:
  - string
  - hashing
  - bijection
---
# Problem Statement

Given a pattern string of letters and a sentence of words, decide whether the sentence follows the pattern: each pattern letter stands for exactly one word, and each word is used by exactly one letter, so the match is one-to-one in both directions.

> **Input:** a string `pattern` and a string `s` of words separated by single spaces.
> **Output:** `true` if there is a one-to-one mapping between the letters of `pattern` and the words of `s` that reproduces `s`, otherwise `false`.

> [!Example] Example
>Input: `pattern = "abba"`, `s = "dog cat cat dog"`
>Output: `true`
>Explanation: `a -> dog` and `b -> cat`. For `s = "dog cat cat fish"` the answer is `false`: the last `a` would need to be `dog` and `fish`. For `pattern = "aaaa"` with `s = "dog cat cat dog"` it is also `false`: one letter cannot stand for different words. For `pattern = "abba"`, `s = "dog dog dog dog"` it is `false`: two different letters cannot share one word.

## Clarifying questions to ask
1. Must the mapping be one-to-one, or only "same letter goes to the same word"? (One-to-one: different letters cannot map to the same word. Both directions must hold.)
2. What if the number of words differs from the length of the pattern? (Then the answer is `false`: fewer or more words both fail.)
3. How are the words separated? (By a single space, with no leading or trailing spaces, so splitting on `' '` is safe.)
4. Which characters appear? (Lowercase letters in the pattern, lowercase letters and spaces in `s`.)

> [!check] Constraints
> - `1 <= pattern.length <= 300`
> - `1 <= s.length <= 3000`
> - `pattern` contains only lowercase English letters
> - `s` contains lowercase English letters and spaces, with no leading or trailing space, and every word separated by a single space
>
> Reading both strings once is `O(n + m)`, a few thousand steps. The alphabet of `pattern` is 26, so an array covers the letters. The words are strings of any length, so they need a hash map.

# Optimal Approach: Compare the previous occurrence of each letter and each word

> [!Info] Algorithm
> Keep an array `lastLetter[26]` and a hash map `lastWord` from word to int. Each stores the 1-based position of the previous occurrence, and `0` means "not seen". The words are read in place as views into `s`, so nothing is copied.
> For each pattern index `i`:
> 1. If the words have run out, return `false`.
> 2. Read the next word, `word`: the text from the current position up to the next space (or the end).
> 3. If `lastLetter[pattern[i] - 'a'] != lastWord[word]`, return `false`.
> 4. Set both to `i + 1`.
>
> After the loop, return `true` only if no words remain in `s`.

> [!NOTE] Corretness Explanation
> **Claim.** A one-to-one mapping between letters and words exists exactly when the number of words equals the pattern length and, for every `i`, `pattern[i]` and the `i`-th word have the same previous-occurrence position (or neither has appeared before).
> - **Valid mapping implies the check passes.** Let `p` be the previous occurrence of `pattern[i]`. Then the word at `p` equals the word at `i`. If a later position in `(p, i)` held the same word, the mapping being one-to-one would force the same letter there, contradicting that `p` is the latest. So the previous occurrence of the word is also `p`. If the letter is new, the word is new, since an earlier copy of the word would force the same letter earlier.
> - **Check passes implies a valid mapping.** Define `f(pattern[i]) = word[i]`. Follow the chain of previous occurrences to show equal letters give equal words (`f` well defined), and swap the roles of letter and word to show equal words come from equal letters (`f` one-to-one).
> - **Length.** A missing word returns `false` inside the loop, and a leftover word returns `false` after it, so the two lengths must be equal.
>
> **Why `0` is safe.** Positions are 1-based, so `0` is never a real position, and "not seen" cannot be confused with a match.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When I see a one-to-one mapping between two sequences (letters to words, characters to characters), I should think of comparing the previous-occurrence position of each pair, instead of storing the mapping. The only decision is the container: an array when the keys come from a small fixed set, a hash map when the keys are strings.
> Checklist:
> 1. Must the mapping be consistent (same to same) and injective (different to different)?
> 2. Is each side's key set small and fixed (use an array) or open (use a hash map)?
> 3. Do the two sequences need equal length? Check both "too few" and "too many".

## Code:
```c++
class Solution {
public:
    bool wordPattern(const string& pattern, const string& s) {
        array<int, 26> lastLetter{};                    // 1-based position of the previous occurrence, 0 = never seen
        unordered_map<string_view, int> lastWord;
        size_t pos = 0;                                 // start of the next word
        for (size_t i = 0; i < pattern.size(); ++i) {
            if (pos > s.size()) return false;           // fewer words than letters
            size_t end = s.find(' ', pos);
            if (end == string::npos) end = s.size();
            string_view word(s.data() + pos, end - pos);
            pos = end + 1;
            int& l = lastLetter[pattern[i] - 'a'];
            int& w = lastWord[word];
            if (l != w) return false;
            l = w = static_cast<int>(i) + 1;
        }
        return pos > s.size();                          // false if words remain
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(k)` for the hash map, where `k` is the number of distinct words (at most the pattern length), plus a fixed 26-int array. No words are copied, because each key is a view into `s`.
> Time Complexity: `O(n + m)` expected, where `n` is the pattern length and `m` is `s.size()`: every character of `s` is scanned once, and each hash costs time proportional to the word length.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Fewer words than letters (`"ab"`, `"a"`) | The loop reaches `pos > s.size()` and returns `false`. |
> | More words than letters (`"a"`, `"a b"`) | The loop ends with words left, so `pos <= s.size()` and it returns `false`. |
> | Same word for different letters (`"ab"`, `"a a"`) | The letter `b` is new (`0`) but the word `a` was seen (`1`), so it fails. Checking only letter to word would accept it. |
> | Different words for the same letter (`"aa"`, `"a b"`) | The second `a` was seen (`1`) but the word `b` is new (`0`). |
> | A word equal to a letter (`"a"`, `"a"`) | Letters and words are in separate containers, so they cannot collide. |
> | Single letter, single word | Always `true`. |

## Dry Run:
> [!Example] Example
> **Input:** `pattern = "abba"`, `s = "dog cat cat dog"`
>
> | `i` | letter, word | `lastLetter[letter]` | `lastWord[word]` | Equal? | After update |
> |---|---|---|---|---|---|
> | 0 | `a`, `dog` | 0 | 0 | yes | `a = dog = 1` |
> | 1 | `b`, `cat` | 0 | 0 | yes | `b = cat = 2` |
> | 2 | `b`, `cat` | 2 | 2 | yes | `b = cat = 3` |
> | 3 | `a`, `dog` | 1 | 1 | yes | `a = dog = 4` |
>
> No words remain, so the output is `true`.
>
> **Input:** `pattern = "abba"`, `s = "dog cat cat fish"`: at `i = 3`, `lastLetter['a'] = 1` and `lastWord["fish"] = 0`, so it returns `false`.

## Possible Mistakes
- Declaring `map<string, string>` and then calling `find(c)` with a `char`: the key type is `string`, so it does not compile ("no known conversion from `const char` to `const key_type`").
- Keeping both directions in one map, with letters and words as keys: a letter such as `"a"` and a word `"a"` share a key and corrupt each other. Use two containers.
- Not checking the number of words. When `s` runs out, `str >> word` leaves the old word in `word`, so `"ab"` against `"a"` can slip through. When `s` has extra words, the loop ends without looking at them, so `"a"` against `"a b"` passes. Check both.
- Calling `wordpat[key]` on a `std::map` for a missing key inserts it. Here the insert gives `0`, which happens to be the right default, but it is a write hidden in a read.

> [!Bug] Brute Force
> Split `s` into a `vector<string>`, then for every pair `(i, j)` check `pattern[i] == pattern[j]` if and only if `words[i] == words[j]`: `O(n^2)` comparisons.
>
> My first working version used `std::map<char, int>` and `std::map<string, int>` with `istringstream`: `O(n log k)` time, with a copy of each word and heap nodes. The array and `unordered_map<string_view, int>` give expected `O(n + m)` time, with no word copies, and the manual split replaces the stream.

# Related Problems/ Variants
- [x] [Word Pattern - LeetCode](https://leetcode.com/problems/word-pattern/)
- [ ] [Isomorphic Strings - LeetCode](https://leetcode.com/problems/isomorphic-strings/)
- [ ] [Find and Replace Pattern - LeetCode](https://leetcode.com/problems/find-and-replace-pattern/)
- [ ] [Group Anagrams - LeetCode](https://leetcode.com/problems/group-anagrams/)

Container notes: [[array]], [[string_view]], [[unordered_map]]
