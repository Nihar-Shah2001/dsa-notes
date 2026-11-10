---
Pattern: Complement lookup with a hash map
topic: Arrays
subtopic: "[[Hashing]]"
level: Easy
prerequisites:
related_concepts:
  - "[[unordered_map]]"
  - "[[vector]]"
next_concept:
created: 2026-11-07
updated: 2026-11-07
tags:
  - array
  - hashing
  - complement-lookup
---
# Problem Statement

Given an array of integers and a target value, find the indices of two different elements whose values add up to the target.

> **Input:** an integer array `nums` and an integer `target`.
> **Output:** the indices `[i, j]` with `i != j` and `nums[i] + nums[j] == target`, in any order.

> [!Example] Example
>Input: `nums = [2, 7, 11, 15]`, `target = 9`
>Output: `[0, 1]`
>Explanation: `nums[0] + nums[1] = 2 + 7 = 9`. For `nums = [3, 3]`, `target = 6` the answer is `[0, 1]`: the same value may appear at two different indices, but the same index cannot be used twice.

## Clarifying questions to ask
1. Is there always a solution, and how many? (Exactly one valid pair, so the function returns the first one it finds.)
2. Can the same element be used twice? (No, the two indices must differ.)
3. Do I return the values or the indices? (The indices, in any order.)
4. Can the array contain duplicates and negative numbers? (Yes, both.)
5. Is the array sorted? (No. Sorting would lose the original indices unless they are stored with the values.)

> [!check] Constraints
> - `2 <= nums.length <= 10^4`
> - `-10^9 <= nums[i] <= 10^9`
> - `-10^9 <= target <= 10^9`
> - exactly one valid answer exists
>
> With `n = 10^4`, the `O(n^2)` pair check is `10^8` steps, which is borderline. Sorting is `O(n log n)`. The target is `O(n)`.

# Optimal Approach: One pass with a hash map of values already seen

> [!Info] Algorithm
> Keep an `unordered_map<int, int>` from a value to the index where it was seen.
> For each index `i`, left to right:
> 1. The partner of `nums[i]` is `target - nums[i]`. Look it up in the map.
> 2. If it is there, return `{map[partner], i}`.
> 3. Otherwise store `nums[i] -> i` and continue.
>
> Check first and store afterwards, so an element is never paired with itself.

> [!NOTE] Corretness Explanation
> **Invariant.** Before processing index `i`, the map holds every value from `nums[0..i-1]` with the index of an earlier occurrence.
> - **If a valid pair `(j, i)` with `j < i` exists:** when the scan reaches `i`, `nums[j]` is in the map, so the lookup of `target - nums[i]` succeeds and returns indices that add up to `target`. Any pair is found at its larger index, so the first success is a valid answer.
> - **If it returns indices `(j, i)`:** `j` comes from the map, so `j < i`, and `nums[j] + nums[i] = (target - nums[i]) + nums[i] = target`. The indices differ because the current value is stored only after the check.
> - **Duplicates:** for `[3, 3]` with target `6`, the first `3` is stored, the second `3` finds it and returns `[0, 1]`. `emplace` does not overwrite an existing key, which is fine: any earlier index of that value is valid.
>
> **Overflow.** With the constraints, `target - nums[i]` is at most `2 * 10^9` in absolute value, which fits in a 32-bit `int` (limit about `2.147 * 10^9`). If the limits were larger, use `long long`.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When I see "find two elements with a given sum (or difference, or XOR)" in an unsorted array and need their positions, I should think of remembering what I have already seen in a hash map and asking, for each element, whether its complement is already there.
> Checklist:
> 1. Is the question about a pair of elements related by a fixed rule (sum, difference)?
> 2. Do I need the original indices, so sorting would lose information?
> 3. Can I decide for each element in `O(1)` whether its partner appeared earlier? Then one pass is enough.

## Code:
```c++
class Solution {
public:
    vector<int> twoSum(const vector<int>& nums, int target) {
        unordered_map<int, int> seen;            // value -> index of an earlier occurrence
        seen.reserve(nums.size());               // no rehash during the loop
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            auto it = seen.find(target - nums[i]);
            if (it != seen.end()) return {it->second, i};
            seen.emplace(nums[i], i);            // after the check, so an element is never paired with itself
        }
        return {};
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(n)`: the map holds up to `n - 1` entries.
> Time Complexity: `O(n)` expected: one pass with `O(1)` expected work per element. The worst case is `O(n^2)` if an adversary forces every key into one bucket, which does not happen with ordinary tests. For contests, see [[Competitive Coding Tips]] for a randomized hash.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Duplicate values (`[3, 3]`, target `6`) | Check before storing: the second `3` finds the first one. |
> | Target is twice one element (`[3, 2, 4]`, target `6`) | The `3` must not pair with itself. Storing after the check prevents it. |
> | Negative numbers and zero (`[-3, 4, 3, 90]`, target `0`) | The complement is computed with subtraction, so signs need no special case. |
> | Pair at the very end (`[1, 2, 3, 4]`, target `7`) | The answer is found only at the last index. |
> | Extreme values (`[-10^9, 10^9]`, target `0`) | `target - nums[i]` still fits in `int`. |

## Dry Run:
> [!Example] Example
> **Input:** `nums = [2, 7, 11, 15]`, `target = 9`
>
> | `i` | `nums[i]` | Look up `9 - nums[i]` | Found? | Map after |
> |---|---|---|---|---|
> | 0 | 2 | 7 | no | `{2: 0}` |
> | 1 | 7 | 2 | yes, index 0 | return `[0, 1]` |

## Possible Mistakes
- Sorting the array of values and losing the original indices. If you sort, you must carry the index along with each value (pairs), and the cost is `O(n log n)`.
- Storing the element in the map before the lookup: the element then finds itself, so `[3, 2, 4]` with target `6` wrongly returns `[0, 0]`.
- Overwriting the stored index with `map[nums[i]] = i`: harmless here, but unnecessary. `emplace` keeps the first index and states the intent.
- `nums.size() - 1` on an empty vector wraps to a huge number, because `size()` is unsigned. The constraints guarantee `n >= 2`, but the form `size_t j = nums.size() - 1` is a habit to avoid.
- Not reserving the map: it rehashes several times while growing.

> [!Bug] Brute Force
> Try every pair `(i, j)` and check the sum: `O(n^2)` time, `O(1)` space.
>
> My first working version sorted a copy of the array as `pair<value, index>` and scanned it with two pointers from both ends: `O(n log n)` time for the sort and `O(n)` space for the pairs.
> ```c++
> vector<pair<int,int>> values;
> for (size_t i = 0; i < nums.size(); i++) values.push_back({nums[i], i});
> sort(values.begin(), values.end());
> size_t i = 0, j = nums.size() - 1;
> while (i < j) {
>     int sum = values[i].first + values[j].first;
>     if (sum == target) return vector<int>{values[i].second, values[j].second};
>     if (sum > target) j--; else i++;
> }
> return vector<int>{};
> ```
> The hash map removes the sort and the pair array: one pass, no reordering, and the indices come for free.

# Related Problems/ Variants
- [x] [Two Sum - LeetCode](https://leetcode.com/problems/two-sum/)
- [ ] [Two Sum II - Input Array Is Sorted - LeetCode](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/)
- [ ] [3Sum - LeetCode](https://leetcode.com/problems/3sum/)
- [ ] [Two Sum IV - Input is a BST - LeetCode](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/)

Container notes: [[unordered_map]], [[vector]]
