---
Pattern: Count only from run starts (hash set)
topic: Arrays
subtopic: "[[Hashing]]"
level: Medium
prerequisites:
related_concepts:
  - "[[unordered_set]]"
  - "[[set]]"
next_concept:
created: 2026-11-08
updated: 2026-11-08
tags:
  - hashing
  - run-start
---
# Problem Statement

Given an unsorted array of integers, find the length of the longest run of consecutive values (`x, x+1, x+2, ...`), in any order in the array. The solution must run in `O(n)` time.

> **Input:** an unsorted integer array `nums`, possibly with duplicates.
> **Output:** the length of the longest run of consecutive integers present in `nums`.

> [!Example] Example
>Input: `nums = [100, 4, 200, 1, 3, 2]`
>Output: `4`
>Explanation: `1, 2, 3, 4` is the longest run.
>Input: `nums = [0, 3, 7, 2, 5, 8, 4, 6, 0, 1]`
>Output: `9`
>Explanation: `0` to `8`; the duplicate `0` does not extend the run.

## Clarifying questions to ask
1. Can the array be empty? (Yes. The answer is `0`.)
2. Can values repeat? (Yes. A repeat does not lengthen a run.)
3. Must the run be contiguous in the array? (No, only the values matter.)
4. Can values be negative? (Yes.)
5. Is `O(n log n)` allowed? (The statement asks for `O(n)`. Sorting would be `O(n log n)`.)

> [!check] Constraints
> - `0 <= nums.length <= 10^5`
> - `-10^9 <= nums[i] <= 10^9`
>
> `x - 1` and `x + 1` never overflow `int` with these bounds. With values near `INT_MIN` or `INT_MAX` they would.

# Optimal Approach: Hash set, walk only from run starts

> [!Info] Algorithm
> 1. Put every value in an `unordered_set` (duplicates collapse).
> 2. For each value `x` in the set, skip it if `x - 1` is in the set, because `x` is then in the middle of a run.
> 3. Otherwise `x` starts a run: walk `x+1, x+2, ...` while they are in the set, and record the length.
> 4. Return the longest length found.

> [!NOTE] Corretness Explanation
> **Every run is counted.** The first value of a maximal run has no predecessor in the set, so it passes the check in step 2, and the walk finds the whole run.
> **No run is over-counted.** The walk stops at the first missing value, so it cannot extend beyond the run.
> **Each element is touched at most twice.** Once as `x` in the outer loop, and once as a member of the single walk from its run's start. A non-start is only visited by the walk of its own run, and a start is never visited by another run's walk. So the total work is `O(n)`, even though there is a loop inside a loop.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When the question is about runs of consecutive values in unsorted data and the target is `O(n)`, avoid sorting. Use a hash set for `O(1)` membership, and begin the count only where a run begins (`x - 1` absent), so each element is counted once.
> Checklist:
> 1. Is order in the array irrelevant, with only the values mattering?
> 2. Does a membership test for `x - 1` and `x + 1` give everything needed?
> 3. Can I define a unique "start" for each structure, so no work is repeated?

## Code:
```c++
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> values;
        values.reserve(nums.size());
        values.insert(nums.begin(), nums.end());
        int longest = 0;
        for (int x : values) {
            if (values.count(x - 1)) continue;          // x is not the start of a run
            int end = x + 1;
            while (values.count(end)) ++end;
            longest = max(longest, end - x);
        }
        return longest;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(n)`: the set.
> Time Complexity: `O(n)` expected: building the set is `O(n)`, and each element is probed at most twice in total. Hash operations are `O(1)` expected and `O(n)` worst case.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | `nums = []` | `longest` starts at `0`, so the answer is `0`. |
> | One element | A single start, run length `1`. |
> | Many duplicates (`[1,1,1,2,3]`) | The set removes them, so the run is walked once. |
> | Negative values | Membership tests work the same. |
> | Whole array is one run | Exactly one start, and one walk of length `n`. |
> | `INT_MIN` or `INT_MAX` in the input | `x - 1` or `x + 1` would overflow, which is outside the constraints. |

## Dry Run:
> [!Example] Example
> **Input:** `nums = [100, 4, 200, 1, 3, 2]`
>
> | `x` | `x-1` in set? | Action | Run length |
> |---|---|---|---|
> | 100 | no | start; `101` absent | 1 |
> | 4 | yes (3) | skip | |
> | 200 | no | start; `201` absent | 1 |
> | 1 | no | start; `2, 3, 4` present, `5` absent | 4 |
> | 3 | yes (2) | skip | |
> | 2 | yes (1) | skip | |
>
> **Output:** `4`. The loop order over an `unordered_set` is arbitrary, and the result does not depend on it.

## Possible Mistakes
- Using `std::set` and scanning neighbours. Correct, but `O(n log n)` because the set is a balanced tree, so it breaks the `O(n)` requirement.
- Looping over `nums` instead of the set, with no other guard. A run start that appears `n/2` times causes `n/2` full walks of the run, which is `O(n^2)`. Loop over the set (duplicates already removed), or erase the values you walk.
- Erasing values while walking (my first version). It stays correct and fixes the duplicates issue, but a later element of an erased run can pass the `x - 1` check without being a real start. It is harmless only because the values after it are already gone. Looping over the set is simpler and avoids having to argue this.
- Counting from every element, not only run starts. A run of length `L` is then walked `L + (L-1) + ... + 1` times, which is `O(n^2)` in the worst case.
- `int` overflow for values at `INT_MIN` or `INT_MAX`, if the constraints were widened.

> [!Bug] Brute Force
> Sort, then scan and count consecutive differences of `1` (skip equal neighbours). Time `O(n log n)`, space `O(1)` extra if sorting in place.
> A tree set (`std::set`) gives the same behaviour in `O(n log n)` time and `O(n)` space, which was my first version.

# Related Problems/ Variants
- [x] [Longest Consecutive Sequence - LeetCode](https://leetcode.com/problems/longest-consecutive-sequence/)
- [ ] [Contains Duplicate - LeetCode](https://leetcode.com/problems/contains-duplicate/)
- [ ] [Binary Tree Longest Consecutive Sequence - LeetCode](https://leetcode.com/problems/binary-tree-longest-consecutive-sequence/)

Container notes: [[unordered_set]], [[set]]
