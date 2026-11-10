---
topic: Arrays
subtopic: "[[Two pointers]]"
level: Basic
tags:
  - array
  - two-pointers
  - in-place
created: 2026-10-17
updated: 2026-10-17
---
# Problem Statement
Given two arrays sorted in non-decreasing order, merge them into one sorted array stored inside the first array. The first array has exactly enough room at its end for the second array's elements.

> **Input:** `nums1` of length `m + n` (first `m` entries are real data, last `n` are `0` placeholders), `nums2` of length `n`, and the integers `m`, `n`.
> **Output:** Nothing is returned. `nums1` holds all `m + n` elements in sorted order.

> [!Example] Example
> Input: `nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3`
> Output: `nums1 = [1,2,2,3,5,6]`
> Explanation: The arrays being merged are `[1,2,3]` and `[2,5,6]`. The trailing `0`s in `nums1` are only space.

## Clarifying Questions
| # | Question | What it settles |
|---|---|---|
| 1 | Are `m` or `n` allowed to be `0`? | Yes. Both "nothing to merge from `nums2`" and "`nums1` has no real data" must work. |
| 2 | Are the trailing `0`s in `nums1` real data? | No. Only `nums1[0..m-1]` is data, so use `m`, not `nums1.size()`. |
| 3 | Are duplicates and negative values allowed? | Yes (non-decreasing order, values from `-10^9` to `10^9`). Tie-breaking between equal values does not change the output. |
| 4 | Should anything be returned? | No, the result must be written into `nums1`. |
| 5 | Is extra memory allowed? | The follow-up asks for `O(m + n)` time. In-place `O(1)` extra space is the interesting goal. |

## Constraints
> [!check] Constraints
> - `nums1.length == m + n`, `nums2.length == n`
> - `0 <= m, n <= 200`, `1 <= m + n <= 200`
> - `-10^9 <= nums1[i], nums2[j] <= 10^9`
>
> `n` is tiny, so even `O(n²)` passes. The follow-up asks for `O(m + n)`, so that is the target.

# Edge Cases
> [!Warning] Edge Cases
>
> | Case | Input | Output | What it tests |
> |---|---|---|---|
> | `nums2` empty | `nums1=[1], m=1, nums2=[], n=0` | `[1]` | The loop must not run. |
> | `nums1` has no real data | `nums1=[0], m=0, nums2=[1], n=1` | `[1]` | `i < 0` from the start, so the `i >= 0` check must come first and `nums1[-1]` is never read. |
> | All of `nums2` is smaller | `nums1=[4,5,6,0,0,0], nums2=[1,2,3]` | `[1,2,3,4,5,6]` | Every `nums1` element shifts right, then `nums2` fills the front. |
> | All of `nums2` is larger | `nums1=[1,2,3,0,0,0], nums2=[4,5,6]` | `[1,2,3,4,5,6]` | `nums2` is written first and `nums1` is never moved. |
> | Equal values across arrays | `nums1=[1,2,3,0,0,0], nums2=[2,5,6]` | `[1,2,2,3,5,6]` | Ties are handled consistently. |
> | Real zeros in the data | `nums1=[0,0,0,0], m=2, nums2=[0,0], n=2` | `[0,0,0,0]` | Data zeros must not be confused with placeholder zeros. |

# Optimal Approach

> [!Info] Algorithm
> Fill `nums1` from the back, so the free space is used first and no unread element is overwritten.
> Maintain three indices:
> - `i = m - 1` → last unmerged element of `nums1`
> - `j = n - 1` → last unmerged element of `nums2`
> - `k = m + n - 1` → next position to write in `nums1`
>
> While `nums2` still has unmerged elements (`j >= 0`):
> 1. If `i >= 0` and `nums1[i] > nums2[j]`, write `nums1[i]` to `nums1[k]` and move `i` back.
> 2. Otherwise (`nums1` is exhausted, or `nums2[j] >= nums1[i]`), write `nums2[j]` to `nums1[k]` and move `j` back.
> 3. Move `k` back by one.
>
> When `nums2` is exhausted, stop. The remaining `nums1[0..i]` is already in its final place.

> [!NOTE] Correctness Explanation
> **Invariant**
> At the start of each iteration:
> 1. `nums1[k+1 .. m+n-1]` holds the `m+n-1-k` largest elements of the combined input, in sorted order.
> 2. The unmerged elements are exactly `nums1[0..i]` and `nums2[0..j]`.
> 3. `k = i + j + 1`, since there are `(i+1) + (j+1)` unmerged elements and `k+1` free slots.
>
> **Why the next element is correct.** Both arrays are sorted, so the largest unmerged element is `max(nums1[i], nums2[j])`. It is the correct value for position `k`.
>
> **Why nothing is overwritten.** While `j >= 0`, `k = i + j + 1 >= i + 1 > i`. So position `k` is outside the unread part `nums1[0..i]`, and writing there destroys nothing still needed.
>
> **Termination.** Each iteration decreases `i + j` by one, and the loop ends when `j < 0`. Then `k = i + j + 1 = i`, so `nums1[0..i]` already sits at positions `0..k`, in sorted order and not larger than anything to its right. Nothing more needs to be moved.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> **When I see** a result that must be stored in place in an array with free space at its end, and a front-to-back write would overwrite elements I have not read yet (or force me to shift them), **I should think** fill from the back, where the free space is, and place the largest remaining element first.
>
> **Checklist:**
> 1. Must the result be written in place into one of the input arrays?
> 2. Is there free space at the end, with the final size known?
> 3. Would a forward write overwrite unread data, or force `O(n)` shifts per element?
> 4. Are the inputs sorted, so the largest remaining element is at the end of each?
>
> **Does not apply when:**
> - There is no free space (see the variant below).
> - The inputs are not sorted, so the largest remaining element is not at a known position.
> - The inputs are linked lists. Merging forward there overwrites nothing.

# Code
```cpp
#include <vector>

using namespace std;

void merge(vector<int>& nums1, int m, vector<int>& nums2, int n)
{
	int i = m - 1, j = n - 1, k = m + n - 1;

	while(j >= 0)
	{
		if(i >= 0 && nums1[i] > nums2[j])
			nums1[k--] = nums1[i--];
		else
			nums1[k--] = nums2[j--];
	}
}
```

# Complexity Analysis
> [!Note] Complexity
> Time Complexity: `O(m + n)` - each iteration places one element, and there are at most `m + n` placements
> Space Complexity: `O(1)` - three integer indices, no extra array

# Dry Run
> [!Example] Example
> **Input:** `nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3`
>
> Start: `i = 2`, `j = 2`, `k = 5`
>
> | Step | `i` | `j` | `k` | `nums1[i] > nums2[j]` | Action | `nums1` after |
> |---|---|---|---|---|---|---|
> | 1 | 2 | 2 | 5 | `3 > 6` false | write `nums2[2]` | `[1,2,3,0,0,6]` |
> | 2 | 2 | 1 | 4 | `3 > 5` false | write `nums2[1]` | `[1,2,3,0,5,6]` |
> | 3 | 2 | 0 | 3 | `3 > 2` true | write `nums1[2]` | `[1,2,3,3,5,6]` |
> | 4 | 1 | 0 | 2 | `2 > 2` false | write `nums2[0]` | `[1,2,2,3,5,6]` |
>
> After step 4, `j = -1`, so the loop stops.
>
> **Output:** `[1,2,2,3,5,6]`

# Possible Mistakes

> [!Bug] Brute Force
> Copy `nums2` into `nums1[m..m+n-1]`, then sort `nums1`.
> Time: `O((m+n) log(m+n))`, Space: `O(1)` or `O(log(m+n))` for the sort.
>
> A second brute force merges from the front into a temporary array, then copies back.
> Time: `O(m+n)`, Space: `O(m+n)`.
>
> Merging from the front in place needs shifting of `nums1`, which costs `O(m·n)`.
> Filling from the back removes the need for the extra array and the shifting.

# Think About
> [!Question] Think About
> What if `nums1` had no free space at the end, and both arrays had to be modified in place so that `nums1` keeps the smallest elements and `nums2` the largest (the GFG variant)? Does filling from the back still work?
>
> **My answer:**
> **Algorithm that handles it:** 

# Related Problems
- [x] [Merge Sorted Array - LeetCode](https://leetcode.com/problems/merge-sorted-array/)
- [ ] [Merge Two Sorted Lists II - InterviewBit](https://www.interviewbit.com/problems/merge-two-sorted-lists-ii/)

Container note: [[vector]]

# Variants
- [ ] [Merge Without Extra Space - GeeksforGeeks](https://www.geeksforgeeks.org/problems/merge-two-sorted-arrays-1587115620/1)

# What to Solve Next
- [ ] 

# Concept links
- Subtopic: [[Two pointers]]
