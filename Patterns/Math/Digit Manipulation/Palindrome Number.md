---
Pattern: Reverse half of the digits
topic: Math
subtopic: "[[Digit Manipulation]]"
level: Easy
prerequisites:
related_concepts:
  - "[[string]]"
next_concept:
created: 2026-11-08
updated: 2026-11-08
tags:
  - math
  - digits
  - palindrome
---
# Problem Statement

Given an integer `x`, decide whether it reads the same forwards and backwards in base 10.

> **Input:** a 32-bit signed integer `x`.
> **Output:** `true` if `x` is a palindrome, otherwise `false`.

> [!Example] Example
>Input: `x = 12321`
>Output: `true`
>Input: `x = -121`
>Output: `false`
>Explanation: read backwards it is `121-`, which is not the same.
>Input: `x = 10`
>Output: `false`
>Explanation: backwards it is `01`, which is not `10`.

## Clarifying questions to ask
1. Are negative numbers ever palindromes? (No. The minus sign has no match at the other end.)
2. Is `0` a palindrome? (Yes.)
3. Can I convert the number to a string? (Allowed here. The usual follow-up asks for no string.)
4. Is the input guaranteed to fit in a 32-bit `int`? (Yes. A reversed value may not fit, which is the main trap.)

> [!check] Constraints
> - `-2^31 <= x <= 2^31 - 1`
>
> At most 10 digits, so any `O(digits)` solution is instant. The point of the problem is avoiding overflow and extra space.

# Optimal Approach: Reverse only the second half of the digits

> [!Info] Algorithm
> 1. If `x < 0`, or `x` ends in `0` and is not `0` itself, return `false`.
> 2. Move digits from the end of `x` into `reversedHalf` (`reversedHalf = reversedHalf * 10 + x % 10; x /= 10`) while `x > reversedHalf`.
> 3. When the loop stops, the two numbers hold the two halves. Compare them:
>    - Even number of digits: `x == reversedHalf`.
>    - Odd number of digits: `x == reversedHalf / 10`, which drops the middle digit.

> [!NOTE] Corretness Explanation
> **Stopping rule.** Each step shortens `x` by one digit and lengthens `reversedHalf` by one. `x > reversedHalf` stops at the middle: for an even digit count, both have the same number of digits and the loop ends there. For an odd count, `reversedHalf` ends with one more digit, the middle one.
> **Comparison.** `x` holds the first half and `reversedHalf` holds the second half in reverse. They are equal exactly when the digits mirror each other.
> **Why the trailing-zero check.** For `x = 10` the loop moves `0`, then `1`, and ends with `x = 0` and `reversedHalf = 1`. Then `x == reversedHalf / 10` is `0 == 0`, a false positive. A number ending in `0` can only be a palindrome if it starts with `0`, which only `0` itself does, so it is rejected up front.
> **No overflow.** `reversedHalf` stops growing as soon as it reaches or passes `x`, so it never holds more than about half the digits (at most 5 or 6 digits for a 10-digit input). The full reverse of a 10-digit number can exceed `INT_MAX`; the half cannot.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> Palindrome check on a number with the usual "no extra space or no string" follow-up means: peel digits off the end, build the mirror of only the half you have passed, and compare the halves. Reversing all digits risks overflow and does twice the work.
> Checklist:
> 1. Does the check depend only on mirrored positions?
> 2. Can I stop at the middle and compare, instead of going all the way?
> 3. Which values need a special case (negative, trailing zeros, odd length)?

## Code:
```c++
class Solution {
public:
    bool isPalindrome(int x) {
        if (x < 0 || (x % 10 == 0 && x != 0)) return false;   // negatives, and numbers ending in 0 (except 0)
        int reversedHalf = 0;
        while (x > reversedHalf) {                            // stop at the middle digit
            reversedHalf = reversedHalf * 10 + x % 10;
            x /= 10;
        }
        return x == reversedHalf || x == reversedHalf / 10;   // even length, or odd length (drop the middle digit)
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)`: two integers.
> Time Complexity: `O(log x)`: about half the digits are processed. In practice at most 5 loop iterations for a 32-bit `int`.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | `x < 0` | Always `false`, rejected before any arithmetic. |
> | `x = 0` | The trailing-zero check lets it through, and the loop does not run: `0 == 0`, so `true`. |
> | `x = 10`, `100` | Ends in `0`, so the early return gives `false`. |
> | Odd length (`12321`) | The loop ends with `x = 12`, `reversedHalf = 123`, and `123 / 10 == 12`. |
> | Even length (`1221`) | The loop ends with `x = 12`, `reversedHalf = 12`. |
> | `x = 2147483647` | A 10-digit value: `reversedHalf` stays small, so no overflow. |
> | Single digit (`x = 5`) | The loop runs once (`x = 0`, `reversedHalf = 5`), and `0 == 5 / 10` is `true`. |

## Dry Run:
> [!Example] Example
> **Input:** `x = 12321`
>
> | Step | `x` | `reversedHalf` | `x > reversedHalf`? |
> |---|---|---|---|
> | start | 12321 | 0 | yes |
> | 1 | 1232 | 1 | yes |
> | 2 | 123 | 12 | yes |
> | 3 | 12 | 123 | no, stop |
>
> `x == reversedHalf` is `12 == 123`, false. `x == reversedHalf / 10` is `12 == 12`, true. **Output:** `true`

## Possible Mistakes
- `stoi(reversed_string)` raises `std::out_of_range` when the reverse does not fit in an `int` (for example `x = 1534236469`). The reverse is not needed: a string can be compared directly.
- Reversing the whole number into an `int`: overflows for 10-digit inputs. Using `long long` avoids it, but then `int(reversenum) == x` truncates a value above `INT_MAX`. Compare as `long long` if you reverse everything.
- Forgetting numbers that end in `0`: `10` would pass the half comparison without the early return.
- Treating negatives as palindromes of their digits (`-121`). They are always `false`.
- Looping with `x >= reversedHalf` instead of `>`: for `x = 11` the loop runs one step too many and the comparison breaks. The strict `>` stops at the middle.

> [!Bug] Brute Force
> Convert to a string and compare the two halves. This is the version I wrote first, and it is already `O(log x)` time:
> ```c++
> bool isPalindrome(int x) {
>     if (x < 0) return false;
>     string s = to_string(x);
>     return std::equal(s.begin(), s.begin() + s.size() / 2, s.rbegin());
> }
> ```
> Time `O(log x)`. Space `O(log x)` for the string, at most 11 characters, so effectively constant. The saved solution removes the string and does about half the digit work.
> Full reverse with `long long` (also correct for every 32-bit `int`) uses `O(1)` space but processes every digit and needs the wider type.

# Related Problems/ Variants
- [x] [Palindrome Number - LeetCode](https://leetcode.com/problems/palindrome-number/)
- [ ] [Reverse Integer - LeetCode](https://leetcode.com/problems/reverse-integer/)
- [ ] [Valid Palindrome - LeetCode](https://leetcode.com/problems/valid-palindrome/)
- [ ] [Palindrome Linked List - LeetCode](https://leetcode.com/problems/palindrome-linked-list/)

Container notes: [[string]]
