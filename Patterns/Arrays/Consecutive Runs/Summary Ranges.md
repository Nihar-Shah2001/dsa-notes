---
Pattern: Group consecutive values into runs in one pass
topic: Arrays
subtopic: "[[Consecutive Runs]]"
level: Easy
prerequisites:
related_concepts:
  - "[[Longest Consecutive Sequence]]"
  - "[[string]]"
next_concept:
created: 2026-11-12
updated: 2026-11-12
tags:
  - array
  - runs
  - two-pointers
---
# Problem Statement

Given a sorted array of distinct integers, return the smallest list of ranges that covers exactly the same numbers. A range `[a, b]` is written `"a->b"` when `a != b` and `"a"` when `a == b`.

> **Input:** a sorted, strictly increasing integer array.
> **Output:** a list of strings, one per maximal run of consecutive integers.

> [!Example] Example
>Input: `nums = [0, 1, 2, 4, 5, 7]`
>Output: `["0->2", "4->5", "7"]`
>Input: `nums = [0, 2, 3, 4, 6, 8, 9]`
>Output: `["0", "2->4", "6", "8->9"]`

## Clarifying questions to ask
1. Is the array sorted, and are the values distinct? (Yes to both, strictly increasing.)
2. Can it be empty? (Yes. Return an empty list.)
3. Are negative numbers and the extreme `int` values possible? (Yes.)
4. Can a range have length 1? (Yes, written as the bare number.)

> [!check] Constraints
> - `0 <= nums.length <= 20`
> - `-2^31 <= nums[i] <= 2^31 - 1`
> - All values are unique and sorted in ascending order.
>
> One pass is enough. Because values can be near `INT_MIN` and `INT_MAX`, differences such as `nums[i + 1] - nums[i]` can overflow.

# Optimal Approach: One pass, close a range when the run breaks

> [!Info] Algorithm
> 1. Keep `start`, the index where the current run began.
> 2. For each index `i`, if `nums[i + 1] - 1 == nums[i]` (and `i + 1` exists), the run goes on: continue.
> 3. Otherwise the run ends at `i`. Write `nums[start]` if `start == i`, else `nums[start]->nums[i]`.
> 4. Set `start = i + 1` and continue.

> [!NOTE] Corretness Explanation
> **Invariant.** At the start of each iteration, `nums[start .. i]` is a run of consecutive values, and `start` is where it began.
> **Closing.** A run ends exactly when the next value is not `nums[i] + 1`, or there is no next value. Those are the two cases the condition tests. Because the array is strictly increasing, a run that ends cannot resume later, so every range is maximal.
> **Last run.** The `i + 1 < n` check makes the final index close its run with no extra code after the loop.
> **Overflow.** `nums[i + 1] - 1 == nums[i]` instead of `nums[i + 1] - nums[i] == 1`: since `nums[i + 1] > nums[i] >= INT_MIN`, subtracting `1` from `nums[i + 1]` cannot go below `INT_MIN`. The difference form can overflow, for example `INT_MAX - INT_MIN`.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> Grouping adjacent elements that satisfy a relation (consecutive, equal, increasing) into maximal blocks: keep the start of the current block, extend while the next element belongs, close it when it does not.
> Checklist:
> 1. Is the input ordered so that blocks are contiguous?
> 2. What test says "the next element continues the block"?
> 3. Can the last block be closed inside the loop, so no code is repeated after it?

## Code:
```c++
class Solution {
public:
    vector<string> summaryRanges(vector<int>& nums) {
        vector<string> ranges;
        const int n = static_cast<int>(nums.size());
        for (int start = 0, i = 0; i < n; ++i) {
            if (i + 1 < n && nums[i + 1] - 1 == nums[i]) continue;        // the run goes on
            ranges.push_back(start == i ? to_string(nums[start])
                                        : to_string(nums[start]) + "->" + to_string(nums[i]));
            start = i + 1;
        }
        return ranges;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)` extra, apart from the output list of up to `n` strings.
> Time Complexity: `O(n)`: one pass, with `O(1)` work per element (the string conversion cost depends on the number of digits, at most 11).

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Empty array | The loop does not run: empty result. |
> | One element | `start == i`, so the bare number is written. |
> | One run covering everything | A single range from the first to the last element. |
> | No two values consecutive | Every element is its own range. |
> | `INT_MIN`, `INT_MIN + 1`, `INT_MAX - 1`, `INT_MAX` | The `- 1` form avoids overflow. |
> | Negative numbers (`[-3, -2, 0]`) | `"-3->-2"` and `"0"`. |

## Dry Run:
> [!Example] Example
> **Input:** `[0, 1, 2, 4, 5, 7]`
>
> | `i` | `nums[i]` | Next continues? | Action |
> |---|---|---|---|
> | 0 | 0 | yes (1) | continue |
> | 1 | 1 | yes (2) | continue |
> | 2 | 2 | no (4) | push `"0->2"`, `start = 3` |
> | 3 | 4 | yes (5) | continue |
> | 4 | 5 | no (7) | push `"4->5"`, `start = 5` |
> | 5 | 7 | no next | push `"7"`, `start = 6` |
>
> **Output:** `["0->2", "4->5", "7"]`

## Possible Mistakes
- The same "push a range" code written twice, once inside the loop and once after it for the last run. The `i + 1 < n` guard lets the loop close the last run, so one copy is enough.
- Special cases for an empty array and a single element before the loop. The general loop already handles both.
- `nums[i + 1] - nums[i] == 1` can overflow when the values span a large range (for example, `INT_MIN` and `INT_MAX` adjacent in the array). Compare `nums[i + 1] - 1 == nums[i]`.
- A `size_t` loop bound with `nums.size() - 1`: for an empty vector that wraps around to a huge number, so the early return for the empty case is needed. An `int` bound (`n`) avoids this.
- Comparing an `int` index with `nums.size() - 1` (signed against unsigned) triggers sign-compare warnings.

> [!Bug] Brute Force
> For every starting element, scan forward as long as the values stay consecutive, and skip the elements already covered. That is still `O(n)` in total. There is no asymptotically slower natural version.
> My own solution was correct and `O(n)`: it kept a `begin` and an `end` index, wrote the range inside the loop and again after the loop, and returned early for sizes `0` and `1`. The saved version is the same idea with one copy of the range-writing code.

# Related Problems/ Variants
- [x] [Summary Ranges - LeetCode](https://leetcode.com/problems/summary-ranges/)
- [ ] [Missing Ranges - LeetCode](https://leetcode.com/problems/missing-ranges/)
- [ ] [Longest Consecutive Sequence - LeetCode](https://leetcode.com/problems/longest-consecutive-sequence/)
- [ ] [Data Stream as Disjoint Intervals - LeetCode](https://leetcode.com/problems/data-stream-as-disjoint-intervals/)
- Variant: if the array were unsorted or had duplicates, sort first (`O(n log n)`) and skip equal neighbours, or use a hash set and start runs at values with no predecessor, as in Longest Consecutive Sequence.

Container note: [[string]]
