---
Pattern: Cycle detection in an iterated function
topic: Arrays
subtopic: "[[Hashing]]"
level: Easy
prerequisites:
related_concepts:
  - "[[set]]"
next_concept:
created: 2026-11-08
updated: 2026-11-08
tags:
  - math
  - hashing
  - cycle-detection
---
# Problem Statement

Starting from a positive integer, repeatedly replace it by the sum of the squares of its digits. The number is happy if this process reaches `1`. Otherwise it loops forever in a cycle that does not contain `1`. Decide whether the given number is happy.

> **Input:** a positive integer `n`.
> **Output:** `true` if the process starting at `n` reaches `1`, otherwise `false`.

> [!Example] Example
>Input: `n = 19`
>Output: `true`
>Explanation: `1^2 + 9^2 = 82`, then `8^2 + 2^2 = 68`, then `6^2 + 8^2 = 100`, then `1^2 + 0^2 + 0^2 = 1`. For `n = 2` the values go `2, 4, 16, 37, 58, 89, 145, 42, 20, 4, ...`: a loop that never reaches `1`, so the answer is `false`.

## Clarifying questions to ask
1. Can the process run forever without repeating? (No. Question 3 shows the values stay small, so a repeat is forced.)
2. Can `n` be `0` or negative? (No, `n` is a positive integer.)
3. How large can `n` be? (Up to `2^31 - 1`, which has at most 10 digits.)
4. Does the starting number count as a step? (It is the first value of the sequence. If `n = 1`, the answer is already `true`.)

> [!check] Constraints
> - `1 <= n <= 2^31 - 1`
>
> The sequence is not monotone, so there is no simple stop condition. The target is to decide it in `O(log n)` time with no growing memory.

# Optimal Approach: Iterate until the value is 1 or 4

> [!Info] Algorithm
> Replace `n` by the sum of the squares of its digits until `n` is `1` or `4`.
> - If it stops at `1`, the number is happy.
> - If it stops at `4`, it entered the cycle `4 -> 16 -> 37 -> 58 -> 89 -> 145 -> 42 -> 20 -> 4`, so it is not happy.
>
> The digit-square sum is computed with `while (n > 0)`, taking `n % 10` and `n /= 10`.

> [!NOTE] Corretness Explanation
> **The values stay small.** A number with `d` digits has a digit-square sum of at most `81 * d`. For `d >= 4`, `81 * d < 10^(d - 1)`, so the next value is smaller than the current one. For a 10-digit input, the next value is at most `810`. For any value below `1000`, the next value is at most `3 * 81 = 243`. So after the first step the sequence stays in `1..810`, a finite set.
> **A finite set forces a repeat.** The sequence is determined by its current value, so within a finite set it either reaches `1` (where it stays: `1 -> 1`) or enters a cycle.
> **Which cycle.** I ran the loop from every start in `1..810`: each one reaches `1` or `4`, and the only cycle that avoids `1` is the 8-element cycle through `4`. Every input reaches `1..810` after one step, so the check covers every input. That makes `n == 4` a complete test for "unhappy".
>
> Because `4` is the only entry point to the bad cycle, the loop terminates at `1` or `4` for every starting value.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When I see a process that repeats a function on its own output and asks whether it reaches a target or loops, I should think of cycle detection. The options are: a visited set (`O(k)` space), Floyd's slow and fast pointers (`O(1)` space, general), or, when the cycles are known and finite, a check for a known cycle member (`O(1)` space, simplest).
> Checklist:
> 1. Does the next value depend only on the current value?
> 2. Is the state space finite, so a repeat is forced?
> 3. Is the set of cycles small enough to enumerate? If yes, test for a member instead of storing visited values.

## Code:
```c++
class Solution {
public:
    bool isHappy(int n) {
        while (n != 1 && n != 4) {               // every unhappy number falls into the cycle through 4
            int next = 0;
            for (; n > 0; n /= 10) next += (n % 10) * (n % 10);
            n = next;
        }
        return n == 1;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)`: three integers, no container.
> Time Complexity: `O(log n)`: the first digit sum visits the digits of `n`. After that the value is at most 810, so each further step is a constant 3 digits, and the number of steps is bounded by a constant (the path to `1` or `4` is short).

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | `n = 1` | The loop does not run, and the answer is `true`. |
> | `n = 4` | The loop does not run, and the answer is `false`. This is the cycle entry point. |
> | `n = 7` | Happy via `49, 97, 130, 10, 1`. |
> | `n = 2^31 - 1` | A 10-digit input: the first step shrinks it to at most 810, so no overflow occurs. |
> | A power of 10 (`n = 100`) | Zeros add nothing, so it goes to `1` immediately. |

## Dry Run:
> [!Example] Example
> **Input:** `n = 19`
>
> | `n` | Digit-square sum | Stop? |
> |---|---|---|
> | 19 | `1 + 81 = 82` | no |
> | 82 | `64 + 4 = 68` | no |
> | 68 | `36 + 64 = 100` | no |
> | 100 | `1` | `n == 1`, stop |
>
> **Output:** `true`
>
> **Input:** `n = 2`: `2 -> 4`, and `n == 4`, so it returns `false`.

## Possible Mistakes
- Special-casing the last digit (`sum += num * num` after the digit loop). A `while (n > 0)` loop handles every digit uniformly, with no special case.
- An early return for `n == 1` before the loop. It is not needed: the loop condition already handles it.
- Using `long long` for the value. After the first step the value is at most 810, and the input fits in an `int`, so `int` is enough.
- Calling `find` and then `insert` on a `set`. `insert` returns a `pair<iterator, bool>`, and the bool tells you whether the value was new, so one call does both.
- Forgetting that the sequence can loop, so a loop that runs until the value is `1` never ends for an unhappy number.

> [!Bug] Brute Force
> Store every value in a `std::set<int>` and return `false` the first time a value repeats; return `true` when the value reaches `1`. Time is the same `O(log n)`, and space is `O(k)` where `k` is the number of distinct values seen, at most a few dozen here.
> ```c++
> bool isHappy(int n) {
>     std::set<int> seen;
>     while (n != 1) {
>         if (!seen.insert(n).second) return false;   // already seen: a cycle
>         int next = 0;
>         for (; n > 0; n /= 10) next += (n % 10) * (n % 10);
>         n = next;
>     }
>     return true;
> }
> ```
> My first working version had this shape, with a `find`-then-`insert` pair and an extra case for the last digit. Floyd's slow and fast pointers do the same job in `O(1)` space without knowing the cycle, but they compute three digit sums per step against one here.

# Related Problems/ Variants
- [x] [Happy Number - LeetCode](https://leetcode.com/problems/happy-number/)
- [ ] [Linked List Cycle - LeetCode](https://leetcode.com/problems/linked-list-cycle/)
- [ ] [Find the Duplicate Number - LeetCode](https://leetcode.com/problems/find-the-duplicate-number/)

Container note: [[set]]
