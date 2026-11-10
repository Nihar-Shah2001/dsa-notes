---
Pattern: Binary exponentiation (repeated squaring)
topic: Math
subtopic: "[[Fast Exponentiation]]"
level: Medium
prerequisites:
related_concepts:
next_concept:
created: 2026-11-08
updated: 2026-11-08
tags:
  - math
  - binary-exponentiation
  - overflow
---
# Problem Statement

Compute `x` raised to the integer power `n`, where `x` is a real number and `n` is a 32-bit signed integer (possibly negative).

> **Input:** a `double x` and an `int n`.
> **Output:** `x^n` as a `double`.

> [!Example] Example
>Input: `x = 2.0`, `n = 10`
>Output: `1024.0`
>Input: `x = 2.0`, `n = -2`
>Output: `0.25`
>Explanation: `2^-2 = 1 / 2^2`.

## Clarifying questions to ask
1. Can `n` be negative? (Yes. Use `x^-n = (1/x)^n`.)
2. Can `n` be `INT_MIN`? (Yes. `-n` does not fit in an `int`.)
3. Can `x` be `0` with a negative `n`? (Not allowed by the statement: that is a division by zero.)
4. What precision is expected? (A small tolerance, so `double` is enough.)

> [!check] Constraints
> - `-100.0 < x < 100.0`
> - `-2^31 <= n <= 2^31 - 1`
> - The result fits in the range `[-10^4, 10^4]` (as I remember the statement; confidence medium).
>
> Multiplying `x` by itself `n` times is up to `2.1 × 10^9` steps, too slow. The target is `O(log n)`.

# Optimal Approach: Binary exponentiation

> [!Info] Algorithm
> 1. Copy `n` into a `long long power`. Widen first, because `-INT_MIN` does not fit in an `int`.
> 2. If `power < 0`, replace `x` by `1 / x` and `power` by `-power`.
> 3. While `power > 0`:
>    - if the lowest bit of `power` is 1, multiply `result` by the current `x`;
>    - square `x` and shift `power` right by one.
> 4. Return `result`.

> [!NOTE] Corretness Explanation
> **Invariant.** At the start of each iteration, `result * x^power` equals the original answer.
> **Bit set.** If `power` is odd, `x^power = x * x^(power-1)`. Moving one factor of `x` into `result` leaves an even exponent.
> **Halve.** For an even exponent, `x^power = (x^2)^(power/2)`. Squaring `x` and halving `power` preserves the invariant.
> **End.** When `power` reaches `0`, `x^0 = 1` and `result` is the answer. The loop runs once per bit of `|n|`, at most 32 times.
> **Negative `n`.** `x^n = (1/x)^|n|`, so inverting once up front reduces to the non-negative case.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> A repeated operation whose count is large (up to `2^31` or `10^18`) and which is associative (power, matrix power, modular power) can be done in `O(log n)` by squaring the base and reading the exponent's bits.
> Checklist:
> 1. Is the operation associative, so `a^(2k) = (a^k)^2` holds?
> 2. Is the repeat count too large for a loop?
> 3. Do I need modular arithmetic or a wider type to keep intermediate values safe?

## Code:
```c++
class Solution {
public:
    double myPow(double x, int n) {
        long long power = n;                      // widen first: -INT_MIN does not fit in an int
        if (power < 0) { x = 1 / x; power = -power; }
        double result = 1;
        for (; power > 0; power >>= 1, x *= x)    // result * x^power stays equal to the answer
            if (power & 1) result *= x;
        return result;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)`: three scalars.
> Time Complexity: `O(log |n|)`: one iteration per bit of the exponent, at most 32.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | `n = 0` | The loop does not run, so the result is `1`, even for `x = 0`. |
> | `n = INT_MIN` | `power` is a `long long`, so negating is safe. |
> | `x = 1` or `x = -1` with huge `n` | The result is `1` or `-1`, with no overflow. |
> | `n < 0` | `x = 1 / x` first, then the same loop. |
> | `x = 0`, `n > 0` | `result` becomes `0`. |
> | `|x| < 1` with large `|n|` | The result underflows toward `0`, which is the correct limit. |

## Dry Run:
> [!Example] Example
> **Input:** `x = 2`, `n = 10` (binary `1010`)
>
> | `power` | Low bit | `result` | `x` after |
> |---|---|---|---|
> | 10 | 0 | 1 | 4 |
> | 5 | 1 | 4 | 16 |
> | 2 | 0 | 4 | 256 |
> | 1 | 1 | 1024 | 65536 |
>
> **Output:** `1024`

## Possible Mistakes
- `abs(static_cast<long int>(n))`: the unqualified `abs` can resolve to the C `int abs(int)`, which narrows the `long` back to `int`. For `n = INT_MIN` that is `abs(INT_MIN)`, undefined behaviour, and the sanitizer reports "negation of -2147483648". Widen to `long long` and negate with a plain `-power`.
- Negating `n` in an `int` before widening, which has the same problem.
- Using `long double` for everything. Not needed here: the tolerance is loose, and `double` is faster.
- Looping `n` times: `2.1 × 10^9` multiplications.
- Recursing on `n/2` with `n` as an `int` and negating `INT_MIN`.

> [!Bug] Brute Force
> Multiply `x` by itself `|n|` times: `O(|n|)` time, up to about `2 × 10^9` steps. Too slow for the largest `n`.
> My own binary exponentiation used `long double` accumulators, `abs` on the exponent, and `1 / answer` at the end. The logic was right, with the same `O(log n)` time and `O(1)` space.

# Related Problems/ Variants
- [x] [Pow(x, n) - LeetCode](https://leetcode.com/problems/powx-n/)
- [ ] [Super Pow - LeetCode](https://leetcode.com/problems/super-pow/)
- [ ] [Count Good Numbers - LeetCode](https://leetcode.com/problems/count-good-numbers/)
