---
Pattern: Last-occurrence matching for a one-to-one mapping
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
  - bijection
---
# Problem Statement

Given two strings of the same length, decide whether the characters of the first can be replaced to get the second, where every occurrence of a character is replaced by the same character, and two different characters never map to the same one. A character may map to itself.

> **Input:** two strings `s` and `t` of equal length.
> **Output:** `true` if a one-to-one character mapping turns `s` into `t`, otherwise `false`.

> [!Example] Example
>Input: `s = "egg"`, `t = "add"`
>Output: `true`
>Explanation: `e -> a` and `g -> d` turn `"egg"` into `"add"`. For `s = "foo"`, `t = "bar"` the answer is `false`: `o` appears twice in `s` but the two matching letters in `t` are `a` and `r`. For `s = "badc"`, `t = "baba"` it is also `false`: `b` and `d` would both map to `b`.

## Clarifying questions to ask
1. Must the mapping be one-to-one, or only "same letter goes to the same letter"? (One-to-one: two different letters cannot map to the same letter. Both directions must hold.)
2. Can a letter map to itself? (Yes.)
3. Are the lengths equal? (Yes, `t.length == s.length`.)
4. Which characters appear? (Any valid ASCII character, codes 0 to 127, including the NUL character.)

> [!check] Constraints
> - `1 <= s.length <= 5 * 10^4`
> - `t.length == s.length`
> - `s` and `t` consist of any valid ASCII character
>
> One pass is `O(n)`, about `5 * 10^4` steps. The alphabet is fixed at 128, so arrays can replace hash maps.

# Optimal Approach: Compare the previous occurrence of each pair of letters

> [!Info] Algorithm
> Keep two arrays of 128 ints, `lastS` and `lastT`. `lastS[x]` is the 1-based position of the previous occurrence of the character `x` in `s`, and `0` means "not seen". `lastT` does the same for `t`.
> For each index `i`:
> 1. If `lastS[s[i]] != lastT[t[i]]`, return `false`.
> 2. Otherwise set `lastS[s[i]] = lastT[t[i]] = i + 1`.
>
> Return `true` after the loop.

> [!NOTE] Corretness Explanation
> **Claim.** A valid one-to-one mapping `f` exists exactly when, for every `i`, `s[i]` and `t[i]` have the same previous-occurrence position (or neither has appeared before).
> - **Valid mapping implies the check passes.** Let `p` be the previous occurrence of `s[i]` in `s`. Then `t[p] = f(s[p]) = f(s[i]) = t[i]`. If a later position `q` in `(p, i)` also had `t[q] = t[i]`, then `f` being one-to-one would give `s[q] = s[i]`, contradicting that `p` is the latest one. So `p` is also the previous occurrence of `t[i]`. If `s[i]` never appeared before, then neither did `t[i]`: an earlier `t[q] = t[i]` would force `s[q] = s[i]`.
> - **Check passes implies a valid mapping.** Define `f(s[i]) = t[i]`. If `s[i] = s[j]` with `i < j`, follow the chain of previous occurrences from `j` back to `i`. Each step has the same previous position in `t`, so `t[j] = t[i]`, which makes `f` well defined. The same argument with `s` and `t` swapped shows two different letters of `s` never map to the same letter of `t`, so `f` is one-to-one.
>
> **Why `0` is safe.** Positions are 1-based, so `0` is never a real position. This is why the NUL character (code 0) needs no special case.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When I see "do two sequences have the same structure": same letters repeat at the same places, a mapping that is one-to-one in both directions, I should think of comparing the previous-occurrence position of each pair of elements, so that no mapping needs to be stored.
> Checklist:
> 1. Is the mapping required to be consistent (same to same) and injective (different to different)?
> 2. Is the alphabet small and fixed, so an array replaces a hash map?
> 3. Would a stored mapping need a sentinel for "unmapped"? If yes, store positions starting at 1 so `0` is free.

## Code:
```c++
class Solution {
public:
    bool isIsomorphic(const string& s, const string& t) {
        array<int, 128> lastS{}, lastT{};        // 1-based position of the previous occurrence, 0 = never seen
        for (size_t i = 0; i < s.size(); ++i) {
            if (lastS[s[i]] != lastT[t[i]]) return false;
            lastS[s[i]] = lastT[t[i]] = static_cast<int>(i) + 1;
        }
        return true;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)`: two arrays of 128 ints, independent of `n`.
> Time Complexity: `O(n)`: one pass. This is optimal, since every character must be read.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | One side repeats, the other does not (`"foo"`, `"bar"`) | The previous positions differ at the second `o` (1 against 0). |
> | Two letters map to one (`"ab"`, `"aa"`) | At the second index `lastS['b'] = 0` but `lastT['a'] = 1`, so it fails. Checking only "same letter goes to the same letter" would accept it. |
> | A letter maps to itself (`"a"`, `"a"`) | Allowed. |
> | NUL character (`"aa"`, two `'\0'` characters) | Code 0 is a valid character. A mapping array that uses `0` for "unmapped" fails here; positions starting at 1 do not. |
> | Single character | Always `true`. |

## Dry Run:
> [!Example] Example
> **Input:** `s = "egg"`, `t = "add"`
>
> | `i` | `s[i]`, `t[i]` | `lastS[s[i]]` | `lastT[t[i]]` | Equal? | After update |
> |---|---|---|---|---|---|
> | 0 | `e`, `a` | 0 | 0 | yes | `lastS[e] = lastT[a] = 1` |
> | 1 | `g`, `d` | 0 | 0 | yes | `lastS[g] = lastT[d] = 2` |
> | 2 | `g`, `d` | 2 | 2 | yes | `lastS[g] = lastT[d] = 3` |
>
> **Output:** `true`
>
> **Input:** `s = "foo"`, `t = "bar"`: at `i = 2`, `lastS['o'] = 2` and `lastT['r'] = 0`, so it returns `false`.

## Possible Mistakes
- Using `0` as "not mapped" in an array that stores characters. The NUL character is a legal value, so `"aa"` against two NULs wrongly returns `false`. Changing the element type to `unsigned char` does not help: the default `0` is the problem.
- Checking only the `s -> t` direction. `"ab"` against `"aa"` passes that check but is not one-to-one. You need the reverse direction too (here: `lastT`).
- Indexing an array of 128 with a `char` above 127 (negative on most platforms): undefined behavior. The constraints limit input to ASCII, so 128 is enough.
- `map::operator[]` on a missing key inserts it. Reading `arr[t[i]]` on a `std::map` silently grows the map.
- Passing `string s, string t` by value copies both strings. Use `const string&`.

> [!Bug] Brute Force
> For every pair of positions `(i, j)`, check `s[i] == s[j]` if and only if `t[i] == t[j]`: `O(n^2)`.
>
> My first version stored the mapping in a `std::map<char, char>` and the used targets in a `std::map<char, int>`: `O(n log k)` time and `O(k)` space, with heap allocations. Replacing the maps with two 128-element arrays gives `O(n)` time and `O(1)` space but needs a sentinel for "unmapped", and my first array version used `0`, which collides with the NUL character. Storing positions from 1 removes the sentinel and halves the code.

# Related Problems/ Variants
- [x] [Isomorphic Strings - LeetCode](https://leetcode.com/problems/isomorphic-strings/)
- [ ] [Word Pattern - LeetCode](https://leetcode.com/problems/word-pattern/)
- [ ] [Find and Replace Pattern - LeetCode](https://leetcode.com/problems/find-and-replace-pattern/)
- [ ] [Ransom Note - LeetCode](https://leetcode.com/problems/ransom-note/)

Container notes: [[array]], [[string]]
