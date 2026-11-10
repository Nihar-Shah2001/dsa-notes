---
topic: Arrays
subtopic: "[[Two pointers]]"
level: Basic
tags:
  - array
  - two-pointers
  - in-place
  - sorted
created: 2026-10-18
updated: 2026-10-18
---
x₹x# Problem Statement
Given an integer array sorted in non-decreasing order, remove the duplicates in place so that each value appears once. The first `k` positions must hold the distinct values in their original relative order, where `k` is the number of distinct values. Return `k`. What sits after position `k - 1` does not matter.

> **Input:** `nums` (sorted integer array).
> **Output:** `k`, the number of distinct values. `nums[0..k-1]` holds them in sorted order.

> [!Example] Example
> Input: `nums = [0,0,1,1,2]`
> Output: `k = 3`, with `nums[0..2] = [0,1,2]`
> Explanation: The distinct values are `0`, `1` and `2`. They fill the first three slots. The last two slots are ignored.

## Clarifying Questions
| # | Question | What it settles |
|---|---|---|
| 1 | Is the array sorted? | Yes, non-decreasing. This makes equal values adjacent, so a duplicate can be found by comparing with one neighbour. |
| 2 | Must the order of the kept elements be preserved? | Yes. Unlike Remove Element, swapping from the back is not allowed. |
| 3 | What is in `nums` after position `k - 1`? | Anything. Nothing there is checked. |
| 4 | Can the array be empty? | No, at least one element is guaranteed. A general version should return `0` for empty input. |
| 5 | Can extra memory be used? | The point is `O(1)` extra space, so modify `nums` in place. |

## Constraints
> [!check] Constraints
> - Array length from `1` to `3 * 10^4`
> - Values from `-100` to `100`, sorted in non-decreasing order
>
> `n` is small, so even `O(n²)` passes. The goal is `O(n)` time and `O(1)` extra space.

# Edge Cases
> [!Warning] Edge Cases
>
> | Case | Input | Output | What it tests |
> |---|---|---|---|
> | Empty array | `nums=[]` | `0` | The code must not read `nums[0]`. Not in the constraints, but the safe version handles it. |
> | Single element | `nums=[5]` | `1` | The loop never runs. |
> | All distinct | `nums=[1,2,3]` | `3` | Every element is copied onto itself. |
> | All equal | `nums=[2,2,2]` | `1` | The write position never moves. |
> | Duplicates at the end | `nums=[1,2,2]` | `2` | The last element is skipped, not copied. |
> | Negative values | `nums=[-3,-3,0,2]` | `3` | Comparison is by equality, so sign does not matter. |

# Optimal Approach

> [!Info] Algorithm
> Use two pointers that both move forward.
> - `read` scans every element from index `1`.
> - `write` is the next free slot, so `nums[0..write)` holds the distinct values found so far. It starts at `1`, because the first element is always kept.
>
> If `nums[read]` differs from `nums[write - 1]`, the last value kept, it is new. Copy it to `nums[write]` and increase `write`. Otherwise skip it. The answer is `write`.

> [!NOTE] Correctness Explanation
> **Invariant**
> 1. After handling index `read`, `nums[0..write)` contains each distinct value of `nums[0..read]` exactly once, in sorted order.
> 2. `nums[write - 1]` is the largest value kept so far.
>
> **Why the comparison is enough.** The array is sorted, so equal values are adjacent. A value at `read` is a duplicate exactly when it equals the largest value kept so far, which is `nums[write - 1]`. It cannot equal an earlier kept value without equalling the last one.
>
> **Why overwriting is safe.** `write <= read` always, so the slot `nums[write]` has already been read. Nothing at or after `read` is overwritten before it is read.
>
> **Why the comparison source is never stale.** Positions at or after `write` are only changed by writes from `read` at the same index or later, so `nums[write - 1]` holds the last kept value.
>
> **Termination.** `read` increases by one each round, so the loop runs `n - 1` times.
>
> _Draft from the invariant. Rewrite in your own words if the argument you used was different._

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> **When I see** an in-place filter that must keep the order of the survivors, **I should think** a read pointer that scans everything and a write pointer that marks where the next survivor goes.
>
> **Checklist:**
> 1. Is the result stored in place?
> 2. Must the relative order of kept elements stay the same?
> 3. Can I decide whether to keep an element from the element itself and the last kept one?
> 4. Does sorted order make duplicates adjacent?
>
> **Does not apply when:**
> - The order of kept elements is free (a swap-from-both-ends approach writes less).
> - The array is unsorted. Duplicates are no longer adjacent, so comparing with one neighbour is not enough.

# Code
```cpp
#include <vector>

using namespace std;

class Solution
{
public:
	int removeDuplicates(vector<int>& nums)
	{
		int size = nums.size();
		if(size == 0) return 0;

		int write = 1;

		for(int read = 1; read < size; read++)
		{
			if(nums[read] != nums[write - 1]) nums[write++] = nums[read];
		}

		return write;
	}
};
```

> [!Tip] Changes from the first version
> - Compares with `nums[write - 1]`, the last kept value, instead of `nums[read - 1]`. Both work here, but this one is the form that extends to "at most two copies" by using `nums[write - 2]`.
> - Folds `nums[write] = nums[read]` and `write++` into one statement.
> - A `for` loop replaces the manual `j++`.
> - Returns `0` for an empty array.
> - Stores `nums.size()` as an `int` once, which avoids the signed/unsigned comparison.
> - Possible micro-optimization: skip the copy while `write == read`, which only happens before the first duplicate. It saves self-copies but adds a branch, so it rarely pays off.

# Complexity Analysis
> [!Note] Complexity
> Time Complexity: `O(n)` - one pass, `read` visits each index once
> Space Complexity: `O(1)` - two integer variables
>
> Writes: one per distinct value after the first, so at most `k - 1`.

# Dry Run
> [!Example] Example
> **Input:** `nums = [0,0,1,1,2]`. Start: `write = 1`.
>
> | Step | `read` | `nums[read]` | `nums[write - 1]` | Action | `nums` after | `write` |
> |---|---|---|---|---|---|---|
> | 1 | 1 | 0 | 0 | equal, skip | `[0,0,1,1,2]` | 1 |
> | 2 | 2 | 1 | 0 | differs, copy to index 1 | `[0,1,1,1,2]` | 2 |
> | 3 | 3 | 1 | 1 | equal, skip | `[0,1,1,1,2]` | 2 |
> | 4 | 4 | 2 | 1 | differs, copy to index 2 | `[0,1,2,1,2]` | 3 |
>
> **Output:** `k = write = 3`, `nums[0..2] = [0,1,2]`

# Possible Mistakes

> [!Bug] Brute Force
> For each duplicate, shift everything after it one place left.
> Time: `O(n²)`, Space: `O(1)`.
>
> A second option copies the distinct values into a new array, or a set, then copies back.
> Time: `O(n)`, Space: `O(n)`.

> [!Bug] Bugs to avoid
> - Starting `write` at `0`. The first element is always kept, so start at `1`, or the first comparison reads `nums[-1]`.
> - Returning `write - 1` or `read`. The answer is the count, which is `write`.
> - Using this on an unsorted array. Only adjacent duplicates are detected.
> - Forgetting the empty case when the constraints are loosened.

# Think About
> [!Question] Think About
> Suppose each value may appear at most twice. Does comparing with `nums[write - 1]` still work? What do you compare with instead, and why? Then ask the same for "at most `m` copies".
>
> **My answer:**
> **Algorithm that handles it:** 

# Related Problems
- [x] [Remove Duplicates from Sorted Array - LeetCode](https://leetcode.com/problems/remove-duplicates-from-sorted-array/)
- [x] [Remove Element - LeetCode](https://leetcode.com/problems/remove-element/)
- [ ] [Move Zeroes - LeetCode](https://leetcode.com/problems/move-zeroes/)

Container note: [[vector]]

# Variants
- [ ] [Remove Duplicates from Sorted Array II - LeetCode](https://leetcode.com/problems/remove-duplicates-from-sorted-array-ii/)

# What to Solve Next
- [ ] 

# Concept links
- Subtopic: [[Two pointers]]
