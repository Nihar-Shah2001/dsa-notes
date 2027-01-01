---
Pattern: Build a list behind a dummy head, with one loop and a carry
topic: Linked List
subtopic: "[[Dummy Head]]"
level: Medium
prerequisites:
related_concepts:
  - "[[Plus One]]"
next_concept:
created: 2026-11-12
updated: 2026-11-12
tags:
  - linked-list
  - dummy-head
  - carry
---
# Problem Statement

Two non-negative integers are stored in two linked lists, one digit per node, least significant digit first. Add the numbers and return the sum as a linked list in the same format.

> **Input:** two non-empty lists of digits `0..9`, in reverse order.
> **Output:** a list holding the digits of the sum, in reverse order.

> [!Example] Example
>Input: `l1 = [2, 4, 3]` (342), `l2 = [5, 6, 4]` (465)
>Output: `[7, 0, 8]` (807)
>Input: `l1 = [9, 9]`, `l2 = [1]`
>Output: `[0, 0, 1]`
>Explanation: `99 + 1 = 100`, and the final carry becomes a new node.

```c++
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
```

## Clarifying questions to ask
1. Are the digits in reverse order? (Yes, least significant first, which makes the addition a left-to-right walk.)
2. Can the lists have different lengths? (Yes.)
3. Can a list be empty? (No, at least one node each.)
4. Are there leading zeros? (No, except for the number `0` itself.)
5. May I change the input lists? (Not needed. Build a new list.)

> [!check] Constraints
> - Each list has between 1 and 100 nodes.
> - `0 <= Node.val <= 9`
> - No leading zeros, except for the number `0` itself.
>
> The numbers can have 100 digits, too large for any integer type, so add digit by digit. The target is `O(max(m, n))`.

# Optimal Approach: One loop over both lists with a carry

> [!Info] Algorithm
> 1. Start a result list behind a placeholder node (`dummy`), and keep a `tail` pointer at its end.
> 2. Repeat while either list has a node left or the carry is non-zero:
>    - `sum = carry`, plus the digit of `l1` if present, plus the digit of `l2` if present, and advance each list that was used;
>    - append a node with `sum % 10` and move `tail` to it;
>    - set `carry = sum / 10`.
> 3. Return `dummy.next`.

> [!NOTE] Corretness Explanation
> **Invariant.** After `k` iterations, the result holds the lowest `k` digits of the sum, and `carry` is the carry into position `k`. Schoolbook addition works from the least significant digit, which is exactly the list order.
> **A missing digit counts as 0.** A list that ended contributes nothing, so one loop covers equal and unequal lengths.
> **Final carry.** The loop continues while `carry != 0`, so a leftover carry produces one more node. The carry is at most `1`: the largest sum is `9 + 9 + 1 = 19`, so `carry = 19 / 10 = 1` and the leftover digit is `1`. After that node, `sum = 1` gives `carry = 0` and the loop ends.
> **Dummy head.** It removes the special case of creating the first node.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When you build a new linked list node by node, start from a dummy head so that every node, including the first, is appended the same way. When an operation walks two lists in lockstep, treat the shorter one as padded with a neutral value (here `0`), and put every "still more to do" condition (a list, a carry) in the one loop condition.
> Checklist:
> 1. Does the result list start from a node I would otherwise special-case? Use a dummy.
> 2. What is the neutral value for a list that has ended?
> 3. Can the leftover state (the carry) be part of the loop condition?

## Code:
```c++
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy;                                   // placeholder on the stack; the answer starts at dummy.next
        ListNode* tail = &dummy;
        int carry = 0;
        while (l1 || l2 || carry) {                       // a leftover carry still needs one more node
            int sum = carry;
            if (l1) { sum += l1->val; l1 = l1->next; }
            if (l2) { sum += l2->val; l2 = l2->next; }
            tail->next = new ListNode(sum % 10);
            tail = tail->next;
            carry = sum / 10;
        }
        return dummy.next;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(max(m, n))` for the output list, and `O(1)` extra beyond it. The output is required, so this cannot be improved without changing the input lists.
> Time Complexity: `O(max(m, n))`: each node of the longer list is read once, and one more node is created at most for the final carry.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Lists of different lengths | The shorter list contributes `0`. |
> | Final carry (`[9, 9] + [1]`) | The extra node `1` at the end. |
> | Both lists `[0]` | One node `0`, and the carry stays `0`. |
> | All nines in one list and a `1` in the other | The carry runs through every digit. |
> | Sum of exactly 10 at the last digit | `0` with carry `1`, and a new node. |

## Dry Run:
> [!Example] Example
> **Input:** `l1 = [9, 9]`, `l2 = [1]`
>
> | Iteration | `sum` | New node | `carry` after |
> |---|---|---|---|
> | 1 | `0 + 9 + 1 = 10` | `0` | 1 |
> | 2 | `1 + 9 = 10` | `0` | 1 |
> | 3 | `1` (both lists done, carry only) | `1` | 0 |
>
> **Output:** `[0, 0, 1]`

## Possible Mistakes
- Three loops (both lists, then the rest of `l1`, then the rest of `l2`) with the same body copied. A missing list as `0` merges them.
- Filling the first node separately before the loops. A dummy head removes this special case.
- `if (sum >= 10) { digit = sum % 10; carry = 1; } else { digit = sum; carry = 0; }`. `sum % 10` and `sum / 10` give both without a branch.
- Forgetting the final carry after the loops, or handling it in a separate block. Put `|| carry` in the loop condition.
- Allocating the dummy with `new`, and never deleting it: a small leak. A stack-allocated dummy needs no cleanup.
- Reading `l1->val` when `l1` is `nullptr`.

> [!Bug] Brute Force
> Convert each list to an integer, add, and convert back. It fails for lists of up to 100 digits, which overflow any built-in integer type.
> My own solution did the digit-by-digit addition correctly, with `O(max(m, n))` time and `O(max(m, n))` space for the output, using three loops with the same body, a first node built before the loops, a branch for the carry, and a separate block for a final carry. The saved version has the same complexity and about a third of the code.
> In-place alternative: write the sum into the nodes of the longer list and reuse them. It uses `O(1)` extra space, but it changes the input and needs more cases, so ask before doing it.

# Related Problems/ Variants
- [x] [Add Two Numbers - LeetCode](https://leetcode.com/problems/add-two-numbers/)
- [ ] [Add Two Numbers II - LeetCode](https://leetcode.com/problems/add-two-numbers-ii/)
- [ ] [Plus One - LeetCode](https://leetcode.com/problems/plus-one/)
- [ ] [Add Binary - LeetCode](https://leetcode.com/problems/add-binary/)
- [ ] [Merge Two Sorted Lists - LeetCode](https://leetcode.com/problems/merge-two-sorted-lists/)
- Variant: Add Two Numbers II stores the digits most significant first. Reverse the lists, or push the digits on stacks, then run the same loop and build the result by inserting at the front.
