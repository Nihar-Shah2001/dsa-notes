---
Pattern: Count factors of a prime in n! (Legendre's formula)
topic: Math
subtopic: "[[Counting Prime Factors]]"
level: Medium
prerequisites:
related_concepts:
next_concept:
created: 2026-11-08
updated: 2026-11-08
tags:
  - math
  - factorial
  - prime-factors
---
# Problem Statement

Given a non-negative integer `n`, return the number of trailing zeroes in `n!`.

> **Input:** an integer `n`.
> **Output:** how many zeros `n!` ends with.

> [!Example] Example
>Input: `n = 5`
>Output: `1`
>Explanation: `5! = 120`.
>Input: `n = 25`
>Output: `6`
>Explanation: multiples of 5 up to 25 contribute 5 factors, and 25 adds one more.

## Clarifying questions to ask
1. Can `n` be `0`? (Yes. `0! = 1`, so the answer is `0`.)
2. Do I compute the factorial? (No. It is far too large for any built-in type.)
3. How large can `n` be? (I recall `n <= 10^4`, and the solution below also works for the full `int` range.)

> [!check] Constraints
> - `0 <= n <= 10^4`
>
> `n!` has thousands of digits, so it cannot be built. The answer must come from counting factors, in `O(log n)`.

# Optimal Approach: Count the factors of 5

> [!Info] Algorithm
> A trailing zero comes from a factor `10 = 2 * 5`. In `n!` there are always more factors of `2` than of `5`, so the number of zeros equals the number of factors of `5`.
> 1. Repeatedly divide `n` by `5`.
> 2. Add each quotient to the count.
> 3. Stop when `n` reaches `0`.

> [!NOTE] Corretness Explanation
> **Zeros = factors of 5.** The number of zeros is `min(count of 2s, count of 5s)` in the prime factorisation of `n!`. Every second number contributes a `2`, but only every fifth contributes a `5`, so the 5s are the bottleneck.
> **Counting the 5s.** `floor(n/5)` numbers up to `n` are multiples of 5, each with at least one factor of 5. `floor(n/25)` of them have a second factor, `floor(n/125)` a third, and so on. So the total is `floor(n/5) + floor(n/25) + floor(n/125) + ...`.
> **Why dividing `n` works.** `floor(floor(n/5)/5) = floor(n/25)`, so repeatedly doing `n /= 5` produces exactly those terms, with no need to compute the powers of 5.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> "Trailing zeros in n!" or "highest power of `p` dividing `n!`" is a counting question, not a computation: add `floor(n/p) + floor(n/p^2) + ...`.
> Checklist:
> 1. Does the answer depend only on prime factor counts?
> 2. Which prime is the bottleneck (here `5`, since `2`s are more frequent)?
> 3. Can I avoid building large powers by dividing `n` repeatedly?

## Code:
```c++
class Solution {
public:
    int trailingZeroes(int n) {
        int zeros = 0;
        while (n > 0) {          // each pass counts the multiples of 5, 25, 125, ... up to n
            n /= 5;
            zeros += n;
        }
        return zeros;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)`: two integers.
> Time Complexity: `O(log_5 n)`: `n` shrinks by a factor of 5 each pass (at most 14 passes for a 32-bit `int`).

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | `n = 0` | The loop does not run, so the answer is `0`. |
> | `n < 5` (such as `4`) | `n / 5 = 0`, so the answer is `0`. |
> | `n = 25` | The extra factor from `25` gives `5 + 1 = 6`. |
> | `n = 125` | Three levels: `25 + 5 + 1 = 31`. |
> | `n = 2^31 - 1` | Dividing `n` avoids the overflow of a growing power of 5. |

## Dry Run:
> [!Example] Example
> **Input:** `n = 25`
>
> | Pass | `n` after `n /= 5` | `zeros` |
> |---|---|---|
> | 1 | 5 | 5 |
> | 2 | 1 | 6 |
> | 3 | 0 | 6 |
>
> **Output:** `6`

## Possible Mistakes
- `divideby *= 5` in an `int`: at `n >= 5^13 = 1220703125` the next power, `5^14`, overflows `int` (undefined behaviour). It does not matter for `n <= 10^4`, but `INT_MAX` triggers it, and the result is also wrong. Dividing `n` has no overflow at all.
- Computing `n!` and counting its trailing zeros: overflows after `20!` in 64 bits.
- Counting only `floor(n/5)`: misses the extra factors from `25`, `125`, and so on.
- Counting factors of both `2` and `5` and taking the minimum: correct but unnecessary, since the `5`s always limit.

> [!Bug] Brute Force
> Loop over every `i` up to `n`, and for each multiple of `5` divide out all the 5s. Time `O(n)`, space `O(1)`. Fine for `n <= 10^4` but slower than the `O(log n)` formula.
> My own version computed `n / divideby` with `divideby = 5, 25, 125, ...`. The formula was right, with `O(log n)` time and `O(1)` space. Its only flaw was the overflow of `divideby` for the largest `int` inputs.

# Related Problems/ Variants
- [x] [Factorial Trailing Zeroes - LeetCode](https://leetcode.com/problems/factorial-trailing-zeroes/)
- [ ] [Preimage Size of Factorial Zeroes Function - LeetCode](https://leetcode.com/problems/preimage-size-of-factorial-zeroes-function/)
- [ ] [Count Primes - LeetCode](https://leetcode.com/problems/count-primes/)
