---
Pattern: Sliding window of distinct values (hash set)
topic: Arrays
subtopic: "[[Hashing]]"
level: Easy
prerequisites:
related_concepts:
  - "[[unordered_set]]"
  - "[[unordered_map]]"
next_concept:
created: 2026-11-08
updated: 2026-11-08
tags:
  - hashing
  - sliding-window
---
# Problem Statement

Given an integer array `nums` and an integer `k`, decide whether two different indices `i` and `j` exist with `nums[i] == nums[j]` and `|i - j| <= k`.

> **Input:** `nums` and `k`.
> **Output:** `true` if such a pair exists, otherwise `false`.

> [!Example] Example
>Input: `nums = [1, 0, 1, 1]`, `k = 1`
>Output: `true`
>Explanation: the values at indices 2 and 3 are both `1` and the indices differ by 1.
>Input: `nums = [1, 2, 3, 1, 2, 3]`, `k = 2`
>Output: `false`
>Explanation: equal values are always 3 apart.

## Clarifying questions to ask
1. Must the two indices be different? (Yes. A value is not a duplicate of itself.)
2. Can `k` be `0`? (Yes. Then no pair qualifies, so the answer is `false`.)
3. Do I need to return the indices? (No, only `true` or `false`.)
4. Can `k` exceed the array length? (Yes. Then the window is the whole prefix.)

> [!check] Constraints
> - `1 <= nums.length <= 10^5`
> - `-10^9 <= nums[i] <= 10^9`
> - `0 <= k <= 10^5`
>
> `n` up to `10^5` rules out comparing every pair (`10^10`). The target is `O(n)` or `O(n log n)`.

# Optimal Approach: Hash set holding the last `k` elements

> [!Info] Algorithm
> Keep an `unordered_set` of the values at indices `i-k .. i-1`. For each `i`:
> 1. If `i > k`, erase `nums[i-k-1]`, which is now `k+1` positions away.
> 2. Try to insert `nums[i]`. If the insert fails, the value is already in the window, so return `true`.
> 3. After the loop, return `false`.

> [!NOTE] Corretness Explanation
> **Invariant.** Before iteration `i`, the set holds exactly the values of `nums[i-k .. i-1]`.
> **Soundness.** If the insert fails, some `j` in `i-k .. i-1` has `nums[j] == nums[i]`, so `0 < i - j <= k`.
> **Completeness.** If a valid pair `(j, i)` with `j < i` exists, then at iteration `i` the index `j` is inside the window, so the insert fails. We return `true`, unless an earlier pair already returned.
> **Erase is safe.** The window never holds two equal values. If it did, the second one would have failed the insert and returned. So erasing the value `nums[i-k-1]` never removes a copy that belongs to a later position.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> "Two equal elements within distance `k`" means: only the last `k` elements matter, so keep them in a hash container and slide.
> Checklist:
> 1. Is the condition about equal values within a bounded distance?
> 2. Do older elements stop mattering once they fall out of range?
> 3. Is an existence check enough, with no ordering needed? Then a hash set is enough.

## Code:
```c++
class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_set<int> window;                      // holds nums[i-k .. i-1], all distinct
        window.reserve(min(nums.size(), static_cast<size_t>(k) + 1));
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (i > k) window.erase(nums[i - k - 1]);   // nums[i-k-1] is now k+1 away
            if (!window.insert(nums[i]).second) return true;
        }
        return false;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(min(n, k))`: the set never holds more than `k` values.
> Time Complexity: `O(n)` expected: one erase and one insert per element. A hash operation is `O(1)` expected and `O(size)` in the worst case.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | `k = 0` | The set is emptied before each insert, so the answer is `false`. |
> | `k >= n` | The erase never runs, and the set holds the whole prefix. |
> | `nums = [5, 5]`, `k = 0` | Adjacent equal values still fail, because distance 1 is greater than 0. |
> | `nums = [1, 0, 1, 1]`, `k = 1` | The pair at indices 2 and 3 is found. The earlier `1` at index 0 has been erased. |
> | All values distinct | Every insert succeeds, and the answer is `false`. |

## Dry Run:
> [!Example] Example
> **Input:** `nums = [1, 0, 1, 1]`, `k = 1`
>
> | `i` | `nums[i]` | Erase | Window before insert | Insert result |
> |---|---|---|---|---|
> | 0 | 1 | none (`i <= k`) | `{}` | new |
> | 1 | 0 | none (`i <= k`) | `{1}` | new |
> | 2 | 1 | `nums[0] = 1` | `{0}` | new |
> | 3 | 1 | `nums[1] = 0` | `{1}` | fails |
>
> **Output:** `true`

## Possible Mistakes
- `std::abs(values[nums[i]] - i)` with an unsigned index type: `std::abs` has no unsigned overload (compile error), and an unsigned subtraction wraps around. Because you scan left to right, the stored index is always smaller than `i`, so `i - stored` is enough and `abs` is not needed.
- Using `std::map` for the last-seen index: `O(log n)` per operation, `O(n log n)` total, and the ordering is never used.
- Three lookups per element (`find`, `[]` in the check, `[]` in the update). Keep the iterator from one `find`, or use a set so one `insert` does everything.
- An `if/else` that only updates the stored index in one branch. The last seen index should always be overwritten.
- Off-by-one in the erase: the element leaving the window is `nums[i-k-1]`, not `nums[i-k]`.

> [!Bug] Brute Force
> Compare every `i` with the next `k` elements. Time is `O(n·min(n, k))`, which is `10^10` in the worst case. Space is `O(1)`.
> Alternative with the same time as the saved solution: an `unordered_map<int, int>` from value to its last index. Check `i - last <= k`, then overwrite the index. Time is `O(n)` expected, but space is `O(n)` instead of `O(min(n, k))`.
> ```c++
> bool containsNearbyDuplicate(vector<int>& nums, int k) {
>     unordered_map<int, int> last;
>     last.reserve(nums.size());
>     for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
>         auto [it, isNew] = last.try_emplace(nums[i], i);
>         if (!isNew) {
>             if (i - it->second <= k) return true;
>             it->second = i;
>         }
>     }
>     return false;
> }
> ```

# Related Problems/ Variants
- [x] [Contains Duplicate II - LeetCode](https://leetcode.com/problems/contains-duplicate-ii/)
- [ ] [Contains Duplicate - LeetCode](https://leetcode.com/problems/contains-duplicate/)
- [ ] [Contains Duplicate III - LeetCode](https://leetcode.com/problems/contains-duplicate-iii/)

Container notes: [[unordered_set]], [[unordered_map]]
