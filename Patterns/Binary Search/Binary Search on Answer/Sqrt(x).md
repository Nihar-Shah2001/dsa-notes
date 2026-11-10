---
Pattern: Binary search on a monotone predicate
topic: Binary Search
subtopic: "[[Binary Search on Answer]]"
level: Easy
prerequisites:
related_concepts:
next_concept:
created: 2026-11-08
updated: 2026-11-08
tags:
  - binary-search
  - overflow
---
# Problem Statement

Given a non-negative integer `x`, return the integer square root: the largest integer `r` with `r * r <= x`. Do not use a built-in power or square root function.

> **Input:** an integer `x`.
> **Output:** `floor(sqrt(x))`.

> [!Example] Example
>Input: `x = 8`
>Output: `2`
>Explanation: `sqrt(8) = 2.828...`, rounded down to `2`.
>Input: `x = 4`
>Output: `2`

## Clarifying questions to ask
1. Do I round down? (Yes, the result is truncated.)
2. Can `x` be `0`? (Yes, the answer is `0`.)
3. Can `x` be as large as `INT_MAX`? (Yes. Then `mid * mid` overflows an `int`.)
4. Are built-in functions such as `sqrt` or `pow` allowed? (No.)

> [!check] Constraints
> - `0 <= x <= 2^31 - 1`
>
> A linear scan up to `sqrt(x)` is at most about 46,340 steps, which is fine. Binary search brings it down to about 16 steps (the statement hints at `O(log x)`).

# Optimal Approach: Binary search for the largest `mid` with `mid * mid <= x`

> [!Info] Algorithm
> The test `mid * mid <= x` is true for small `mid` and false for large `mid`, so the answer is the boundary.
> 1. Search `mid` in `[1, x]`.
> 2. If `mid <= x / mid` (that is `mid * mid <= x`), record `mid` as the answer so far and search higher.
> 3. Otherwise search lower.
> 4. Return the last recorded answer, and `0` if none was recorded (only when `x = 0`).

> [!NOTE] Corretness Explanation
> **Monotone predicate.** `mid * mid <= x` holds for all `mid` up to `floor(sqrt(x))` and fails for every larger value. Binary search finds the last `true`.
> **Invariant.** `answer` is the largest `mid` tested so far that satisfies the predicate, and everything greater than `high` fails it. When `low > high`, every candidate was ruled in or out, so `answer` is the maximum.
> **No overflow.** For positive `mid`, `mid * mid <= x` is equivalent to `mid <= x / mid` with integer division, because `mid * mid <= x` exactly when `mid <= floor(x / mid)`. The division never leaves the `int` range.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When the answer is the largest (or smallest) value that satisfies a monotone condition, binary search the answer, not an array. Write the condition as a yes/no test, find the boundary, and record the last valid value.
> Checklist:
> 1. Is there a yes/no test that is true up to some point and false after it?
> 2. Does the test cost less than the search space size?
> 3. Can the test overflow? Rewrite it as a division if so.

## Code:
```c++
class Solution {
public:
    int mySqrt(int x) {
        int low = 1, high = x, answer = 0;                  // answer = largest mid seen with mid*mid <= x
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (mid <= x / mid) { answer = mid; low = mid + 1; }   // mid*mid <= x, written as a division so it cannot overflow
            else high = mid - 1;
        }
        return answer;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)`: three integers.
> Time Complexity: `O(log x)`: the range halves each step, about 31 iterations for the largest `int`.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | `x = 0` | `low = 1 > high = 0`, so the loop does not run and the answer is `0`. |
> | `x = 1` | One iteration finds `mid = 1`. |
> | `x = 8` | A non-perfect square: the answer is the floor, `2`. |
> | `x = 2147395600` (`46340^2`) | A perfect square near the top of the range. |
> | `x = INT_MAX` | `mid * mid` would overflow, but `mid <= x / mid` does not. |

## Dry Run:
> [!Example] Example
> **Input:** `x = 8`
>
> | `low` | `high` | `mid` | `mid <= 8 / mid`? | `answer` |
> |---|---|---|---|---|
> | 1 | 8 | 4 | `4 <= 2`, no | 0 |
> | 1 | 3 | 2 | `2 <= 4`, yes | 2 |
> | 3 | 3 | 3 | `3 <= 2`, no | 2 |
> | 3 | 2 | | stop | 2 |
>
> **Output:** `2`

## Possible Mistakes
- `mid * mid` in an `int`: overflows for `mid > 46340`, which is undefined behaviour. Use a `long long` product, or write the test as `mid <= x / mid`.
- Returning `mid` on exact equality and `high` at the end (my first version): correct, but the early return is an extra branch that does not change the result. Recording the answer in the loop is uniform.
- Computing `(low + high) / 2` in an `int`: can overflow when both are large. `low + (high - low) / 2` is safe.
- Starting `low` at `0` and dividing by `mid`: division by zero. Start at `1` and handle `x = 0` through the empty range.
- Computing `mid * mid` twice per iteration. Compute the test once.

> [!Bug] Brute Force
> Try `r = 1, 2, 3, ...` until `r * r > x`, and return `r - 1`. Time `O(sqrt(x))`, about 46,340 steps at most. Space `O(1)`.
> My own binary search used `long long` for `low`, `high` and `mid`, an early return on `mid * mid == x`, and `return high` at the end. It was correct with `O(log x)` time and `O(1)` space. The saved version avoids the wider type and the duplicate multiplication, and uses one uniform condition.
> Newton's method (`r = (r + x / r) / 2`) converges in fewer steps, `O(log log x)` once close to the root, but needs a good starting value and a careful stopping rule.

# Related Problems/ Variants
- [x] [Sqrt(x) - LeetCode](https://leetcode.com/problems/sqrtx/)
- [ ] [Valid Perfect Square - LeetCode](https://leetcode.com/problems/valid-perfect-square/)
- [ ] [Koko Eating Bananas - LeetCode](https://leetcode.com/problems/koko-eating-bananas/)
- [ ] [Capacity To Ship Packages Within D Days - LeetCode](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/)
