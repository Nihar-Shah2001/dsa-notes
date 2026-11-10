---
Pattern: Carry propagation from the least significant digit
topic: Math
subtopic: "[[Digit Manipulation]]"
level: Easy
prerequisites:
related_concepts:
  - "[[vector]]"
next_concept:
created: 2026-11-08
updated: 2026-11-08
tags:
  - math
  - digits
  - carry
---
# Problem Statement

A non-negative integer is stored as an array of its decimal digits, most significant digit first. Add one to the number and return the digits of the result.

> **Input:** a vector of digits `0..9` with no leading zeros (except for the number `0` itself).
> **Output:** the digits of the number plus one.

> [!Example] Example
>Input: `[1, 2, 9]`
>Output: `[1, 3, 0]`
>Input: `[9, 9, 9]`
>Output: `[1, 0, 0, 0]`
>Explanation: the carry runs through every digit and adds a new leading digit.

## Clarifying questions to ask
1. Can the array be empty? (No, at least one digit.)
2. Are there leading zeros? (No, except for the single digit `0`.)
3. May I change the input vector? (Allowed here. Check this in an interview.)
4. Can the number be too large for a built-in integer? (Yes, which is why it is stored as digits.)

> [!check] Constraints
> - `1 <= digits.length <= 100`
> - `0 <= digits[i] <= 9`
> - No leading zeros except the number `0`.
>
> At most 100 digits, so one pass is enough. The target is `O(n)` time.

# Optimal Approach: Walk from the end, stop at the first digit below 9

> [!Info] Algorithm
> 1. Go from the last digit to the first.
> 2. If the digit is less than `9`, add one to it and return: there is no further carry.
> 3. Otherwise set it to `0` (since `9 + 1 = 10`, write `0`, carry `1`) and move to the next digit to the left.
> 4. If the loop ends, every digit was `9` and is now `0`. Set the first digit to `1` and append a `0` at the end.

> [!NOTE] Corretness Explanation
> **Carry.** Adding one to the last digit creates a carry only when that digit is `9`. A carry into the next digit again creates a carry only when that digit is `9`. So the carry chain is exactly the run of trailing `9`s.
> **Stop early.** The first digit below `9` absorbs the carry and ends the chain, so all digits to its left stay unchanged.
> **All nines.** The number is `10^n - 1`, and the result is `10^n`: a `1` followed by `n` zeros. The digits are already all zeros, so setting the first to `1` and appending one `0` gives the answer.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> Arithmetic on a number stored as an array of digits means processing from the least significant end with a carry. Often the carry stops after a few digits, so you can return early.
> Checklist:
> 1. Is the number stored most significant digit first?
> 2. Can the carry run out before reaching the front?
> 3. What happens if the carry goes past the first digit?

## Code:
```c++
class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
            if (digits[i] < 9) { ++digits[i]; return digits; }   // no carry past this digit
            digits[i] = 0;                                       // 9 + 1 = 0, carry 1
        }
        digits[0] = 1;                                           // every digit was 9: 99 -> 100
        digits.push_back(0);
        return digits;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)` extra: the digits are updated in place. The returned vector is a copy of the same `n` or `n + 1` digits, which any answer needs.
> Time Complexity: `O(n)` worst case (all nines), and `O(1)` when the last digit is below `9`.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | `[0]` | Becomes `[1]`. |
> | `[9]` | The loop zeros it, then the fallback gives `[1, 0]`. |
> | `[9, 9, 9]` | Every digit carries: `[1, 0, 0, 0]`. |
> | `[1, 9, 9]` | The carry stops at the `1`: `[2, 0, 0]`. |
> | `[8, 9]` | Only the last digit carries: `[9, 0]`. |
> | Last digit below `9` | One increment, then an immediate return. |

## Dry Run:
> [!Example] Example
> **Input:** `[1, 2, 9]`
>
> | `i` | `digits[i]` | Action | `digits` |
> |---|---|---|---|
> | 2 | 9 | not below 9, set to 0 | `[1, 2, 0]` |
> | 1 | 2 | below 9, increment and return | `[1, 3, 0]` |
>
> **Output:** `[1, 3, 0]`

## Possible Mistakes
- A separate `if` branch for "last digit is 9" before the loop. The loop already handles it, with no special case.
- Copying the input into `digitsp1` first. Not needed: update `digits` in place (confirm in an interview that you may change the input).
- `insert(begin(), 1)` for the all-nines case: shifts all `n` elements, `O(n)`. Setting `digits[0] = 1` and `push_back(0)` is `O(1)` amortized, because everything is already `0`.
- Leaving unreachable code after `return`, such as an unfinished `for (size_t i = digits.size() - 1; i >= 0; ...)`. An unsigned index `>= 0` is always true, so that loop would never end.
- Using `size_t` for the index in a loop that counts down to `0`: it wraps instead of going negative. Use `int`.

> [!Bug] Brute Force
> Convert the digits to an integer, add one, and convert back. It fails for large inputs: 100 digits do not fit in any built-in integer type.
> My first version copied the vector, special-cased a final `9`, and used `insert` at the front for all nines. The idea was right, with `O(n)` time. It needed `O(n)` extra space for the copy, and `O(n)` for the front insert.

# Related Problems/ Variants
- [x] [Plus One - LeetCode](https://leetcode.com/problems/plus-one/)
- [ ] [Add Binary - LeetCode](https://leetcode.com/problems/add-binary/)
- [ ] [Add Two Numbers - LeetCode](https://leetcode.com/problems/add-two-numbers/)
- [ ] [Multiply Strings - LeetCode](https://leetcode.com/problems/multiply-strings/)

Container note: [[vector]]
