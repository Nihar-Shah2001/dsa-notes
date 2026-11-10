---
topic: Arrays
subtopic: "[[Two pointers]]"
level: Basic
tags:
  - array
  - two-pointers
  - in-place
  - partition
created: 2026-10-18
updated: 2026-10-18
---
# Problem Statement
Given an integer array and a value `val`, remove every occurrence of `val` in place. The first `k` positions of the array must hold the elements that are not `val` (in any order), where `k` is how many such elements exist. Return `k`. What sits after position `k - 1` does not matter.

> **Input:** `nums` (integer array) and `val` (integer).
> **Output:** `k`, the count of elements not equal to `val`. `nums[0..k-1]` holds exactly those elements, in any order.

> [!Example] Example
> Input: `nums = [3,2,2,3], val = 3`
> Output: `k = 2`, with `nums[0..1] = [2,2]`
> Explanation: There are two elements that are not `3`. They end up in the first two slots. The last two slots are ignored.

## Clarifying Questions
| # | Question | What it settles |
|---|---|---|
| 1 | Does the order of the kept elements matter? | No. Any order is accepted, which is what makes overwriting from the back allowed. |
| 2 | What is in `nums` after position `k - 1`? | Anything. Nothing there is checked. |
| 3 | Can the array be empty? | Yes. Return `0`. |
| 4 | Can extra memory be used? | The point of the problem is `O(1)` extra space, so modify `nums` in place. |
| 5 | Must the answer be the count only? | Yes, but the first `k` positions must also be correct. |

## Constraints
> [!check] Constraints
> - Array length from `0` to `100`
> - Values from `0` to `50`, and `0 <= val <= 100`
>
> `n` is tiny, so any approach passes. The goal is `O(n)` time and `O(1)` extra space.

# Edge Cases
> [!Warning] Edge Cases
>
> | Case | Input | Output | What it tests |
> |---|---|---|---|
> | Empty array | `nums=[], val=1` | `0` | The loop never runs, so no element is read. |
> | Single element, equal | `nums=[3], val=3` | `0` | The element is overwritten by itself, then `j` becomes `0`. |
> | Single element, different | `nums=[2], val=3` | `1` | Nothing to move. |
> | No occurrences | `nums=[1,2,3], val=4` | `3` | `i` reaches `j = n`, and the loop ends with no overwrites. |
> | All occurrences | `nums=[3,3,3], val=3` | `0` | `j` shrinks to `0`. The copied-in element is itself `val`, so `i` must not advance. |
> | `val` only at the front | `nums=[3,1,2], val=3` | `2` | One overwrite with the last element. |
> | `val` only at the back | `nums=[1,2,3], val=3` | `2` | `i` stops at the `3`, and shrinking `j` is the only move. |

# Optimal Approach

> [!Info] Algorithm
> Keep one pointer at each end. `i` scans from the front. `j` is the end of the range still to be kept, so `nums[0..j)` is the current array and starts as the whole array.
> - If `nums[i]` is not `val`, move `i` right.
> - If `nums[i]` is `val`, overwrite it with the last element of the range, `nums[j - 1]`, and shrink the range with `j--`. Do not move `i`, because the copied-in element has not been checked.
>
> Stop when `i` reaches `j`. The answer is `j`.

> [!NOTE] Correctness Explanation
> **Invariant**
> 1. Every element in `nums[0..i)` is not `val`.
> 2. `nums[i..j)` is not yet checked.
> 3. `nums[0..j)` holds exactly the non-`val` elements of the original array, plus the unchecked ones. Everything from `j` on has been discarded.
>
> **Why the overwrite is safe.** `nums[i]` is `val`, so it is being removed anyway. Copying `nums[j - 1]` into its place keeps that element in the range. The old `nums[j - 1]` slot is discarded. If `i == j - 1`, the element copies onto itself and `j--` drops it.
>
> **Why `i` stays put.** The new `nums[i]` has not been compared with `val`, so it goes through the same test next round.
>
> **Termination.** Each round either increases `i` or decreases `j`, and the loop stops when `i >= j`, after at most `n` rounds.
>
> **Why the answer is right.** At the end `i == j`, so `nums[0..j)` is all checked and contains no `val`. No non-`val` element was discarded, so `j` equals `k`.
>
> _Draft from the invariant. Rewrite in your own words if the argument you used was different._

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> **When I see** an in-place removal or partition where the order of the result does not matter, **I should think** two pointers from opposite ends: replace each bad element at the front with the last element of the range, and shrink the range from the back.
>
> **Checklist:**
> 1. Is the result stored in place?
> 2. Is the order of the kept elements free?
> 3. Is it a yes/no split on each element (equal to `val` or not)?
> 4. Would a forward write pointer copy every kept element, while overwriting from the back touches only the removed ones?
>
> **Does not apply when:**
> - The relative order of kept elements must be preserved (use a write pointer from the front).
> - The split is on more than two groups at once (see Sort Colors).

# Code
```cpp
#include <vector>

using namespace std;

class Solution
{
public:
	int removeElement(vector<int>& nums, int val)
	{
		int i = 0, j = nums.size();

		while(i < j)
		{
			if(nums[i] == val) nums[i] = nums[--j];
			else i++;
		}

		return j;
	}
};
```

# Complexity Analysis
> [!Note] Complexity
> Time Complexity: `O(n)` - a single pass, since every round either advances `i` or shrinks `j`, and `i + (n - j)` is at most `n`
> Space Complexity: `O(1)` - two integer variables
>
> Writes: at most the number of occurrences of `val`. The forward write pointer does one write per kept element.

# Dry Run
> [!Example] Example
> **Input:** `nums = [3,2,2,3], val = 3`. Start: `i = 0`, `j = 4`.
>
> | Step | `i` | `j` | Action | `nums` after |
> |---|---|---|---|---|
> | 1 | 0 | 4 | `nums[0]` is `3`. Copy `nums[3]` into it, `j = 3`. | `[3,2,2,3]` |
> | 2 | 0 | 3 | `nums[0]` is `3` again. Copy `nums[2]` into it, `j = 2`. | `[2,2,2,3]` |
> | 3 | 0 | 2 | `nums[0]` is `2`, so `i = 1`. | `[2,2,2,3]` |
> | 4 | 1 | 2 | `nums[1]` is `2`, so `i = 2`. | `[2,2,2,3]` |
> | 5 | 2 | 2 | `i >= j`, stop. | `[2,2,2,3]` |
>
> **Output:** `k = j = 2`, `nums[0..1] = [2,2]`. Step 2 shows why `i` stays put: step 1 copied in another `3`.

# Possible Mistakes

> [!Bug] Brute Force
> For each element equal to `val`, shift everything after it one place left.
> Time: `O(n²)`, Space: `O(1)`.
>
> A second option copies the kept elements into a new array, then copies back.
> Time: `O(n)`, Space: `O(n)`.
>
> A third option uses one forward write pointer, copying each kept element to the front.
> Time: `O(n)`, Space: `O(1)`. It keeps the order, but writes once per kept element.

> [!Bug] Bugs to avoid
> - Advancing `i` after the overwrite. The copied-in element may also be `val`, as in `[3,3,3]`.
> - Starting `j` at `n - 1` and then reading `nums[j]` as the last element while the loop still uses `i < j`. The last element is then never checked.
> - Using `nums.size() - 1` on an empty vector, which wraps around as an unsigned value.

# Think About
> [!Question] Think About
> This version overwrites instead of swapping and returns `j`. If `val` is rare, how does the number of writes compare with the forward write pointer? What about when `val` is most of the array? What would you change to keep the original order of the kept elements?
>
> **My answer:**
> **Algorithm that handles it:** 

# Related Problems
- [x] [Remove Element - LeetCode](https://leetcode.com/problems/remove-element/)
- [x] [Remove Duplicates from Sorted Array - LeetCode](https://leetcode.com/problems/remove-duplicates-from-sorted-array/)
- [ ] [Move Zeroes - LeetCode](https://leetcode.com/problems/move-zeroes/)

Container note: [[vector]]

# Variants
- [ ] [Sort Colors - LeetCode](https://leetcode.com/problems/sort-colors/)

# What to Solve Next
- [ ] 

# Concept links
- Subtopic: [[Two pointers]]
