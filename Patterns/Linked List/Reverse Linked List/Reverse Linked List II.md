---
Pattern: Reverse a segment of a list in place by moving nodes to the front
topic: Linked List
subtopic: "[[Reverse Linked List]]"
level: Medium
prerequisites:
  - "[[Dummy Head]]"
related_concepts:
  - "[[Add Two Numbers]]"
  - "[[vector]]"
next_concept:
created: 2026-11-13
updated: 2026-11-13
tags:
  - linked-list
  - reverse
  - dummy-head
---
# Problem Statement

Given the head of a singly linked list and two positions `left <= right` (1-based), reverse the nodes from position `left` to position `right`, and return the head of the resulting list.

> **Input:** the head of a list, and `left`, `right` with `1 <= left <= right <= n`.
> **Output:** the list with that segment reversed.

> [!Example] Example
>Input: `[1, 2, 3, 4, 5]`, `left = 2`, `right = 4`
>Output: `[1, 4, 3, 2, 5]`
>Input: `[5]`, `left = 1`, `right = 1`
>Output: `[5]`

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
1. Are positions 1-based? (Yes.)
2. Can `left` equal `right`? (Yes. Nothing changes.)
3. Can `left` be `1`, so the head changes? (Yes.)
4. May I change the node values, or must I re-link nodes? (Re-linking is the safe choice: in an interview the values may be considered "data" that must not be rewritten.)
5. Is one pass required? (A follow-up asks for a single pass.)

> [!check] Constraints
> - The list has `n` nodes, `1 <= n <= 500`.
> - `-500 <= Node.val <= 500`
> - `1 <= left <= right <= n`
>
> I recall these limits from memory (confidence medium). The target is `O(n)` time, and a follow-up asks for one pass and `O(1)` extra space.

# Optimal Approach: One pass with a dummy head, moving each node to the front of the segment

> [!Info] Algorithm
> 1. Put a dummy node before the head, so that `left = 1` is not a special case.
> 2. Walk `before` to the node just before position `left`.
> 3. Let `cur = before->next`: the first node of the segment. It will end up as the last node of the reversed segment.
> 4. Repeat `right - left` times: take `moved = cur->next`, cut it out (`cur->next = moved->next`), and insert it right after `before` (`moved->next = before->next; before->next = moved`).
> 5. Return `dummy.next`.

> [!NOTE] Corretness Explanation
> **Invariant.** After `k` moves, the first `k + 1` nodes of the segment appear in reversed order right after `before`, and `cur` still points to the original first node, which is now at the end of that reversed prefix. Everything after `cur` is the untouched rest of the segment.
> **Step.** `moved = cur->next` is the next node of the original order. Moving it to the front of the reversed prefix extends the reversed prefix by one node, and `cur->next = moved->next` keeps the rest connected.
> **End.** After `right - left` moves, the whole segment is reversed, and `cur->next` already points to the node after the segment, since each cut passed it along.
> **Dummy.** `before` always exists, even when `left = 1`, so the same code handles the head.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> Reversing part of a linked list in place: keep a pointer to the node before the part and the first node of the part, and repeatedly move the node after the first one to the front. A dummy head removes the special case when the part starts at the head.
> Checklist:
> 1. Which node is fixed before the segment (`before`), and which node ends up last in the segment (`cur`)?
> 2. Is each re-link done in an order that never loses the rest of the list?
> 3. Can the segment start at the head? Use a dummy.

## Code:
```c++
class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        ListNode dummy(0, head);                               // lets left == 1 work like any other position
        ListNode* before = &dummy;
        for (int i = 1; i < left; ++i) before = before->next;  // node just before the segment
        ListNode* cur = before->next;                          // first node of the segment, ends up last
        for (int i = left; i < right; ++i) {                   // move cur's successor to the front of the segment
            ListNode* moved = cur->next;
            cur->next = moved->next;
            moved->next = before->next;
            before->next = moved;
        }
        return dummy.next;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)`: a few pointers, with no copy of the values.
> Time Complexity: `O(right)`: one pass, at most `n` steps, with `O(1)` work per step.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | `left == right` | The inner loop runs zero times, and the list is unchanged. |
> | `left == 1` | `before` is the dummy, and the head changes. |
> | `right == n` | The last move reaches the tail, and `cur->next` ends as `nullptr`. |
> | Whole list (`left = 1`, `right = n`) | Same as reversing the entire list. |
> | Two nodes | One move swaps them. |
> | One node | `left == right == 1`, no change. |

## Dry Run:
> [!Example] Example
> **Input:** `[1, 2, 3, 4]`, `left = 2`, `right = 3`
>
> | Step | List (dummy omitted) | `before` | `cur` | `moved` |
> |---|---|---|---|---|
> | Start | `1 -> 2 -> 3 -> 4` | `1` | `2` | |
> | Move once | `1 -> 3 -> 2 -> 4` | `1` | `2` | `3` |
>
> The loop ran `right - left = 1` time. **Output:** `[1, 3, 2, 4]`

## Possible Mistakes
- Copying the segment's values into a `vector`, reversing it, and writing the values back (my first solution). It is correct and `O(n)` time, but it needs `O(right - left + 1)` extra space, it rewrites values instead of re-linking nodes, and it walks the segment twice.
- Reversing the segment and forgetting to reconnect both ends (the node before it and the node after it).
- Not using a dummy node, so `left = 1` needs a separate branch to update the head.
- Re-linking in the wrong order (for example `moved->next = before->next` before cutting `moved` out), which loses the rest of the list.
- Off-by-one in the loop counts: the number of moves is `right - left`, not `right - left + 1`.
- Walking `before` to position `left` instead of `left - 1`.

> [!Bug] Brute Force
> Copy the values of positions `left..right` into a vector, reverse it, and write them back. `O(n)` time, `O(k)` extra space with `k = right - left + 1`, and it changes values instead of links.
> Another version: cut the segment out, reverse it with the standard three-pointer reversal, and re-attach both ends. It is `O(1)` extra space, but needs four pointers and separate handling of the head.
> The saved version is `O(n)` time, `O(1)` extra space, and one pass.

# Related Problems/ Variants
- [x] [Reverse Linked List II - LeetCode](https://leetcode.com/problems/reverse-linked-list-ii/)
- [ ] [Reverse Linked List - LeetCode](https://leetcode.com/problems/reverse-linked-list/)
- [ ] [Reverse Nodes in k-Group - LeetCode](https://leetcode.com/problems/reverse-nodes-in-k-group/)
- [ ] [Swap Nodes in Pairs - LeetCode](https://leetcode.com/problems/swap-nodes-in-pairs/)
- [ ] [Palindrome Linked List - LeetCode](https://leetcode.com/problems/palindrome-linked-list/)
- Variant: Reverse Nodes in k-Group applies the same segment reversal repeatedly, `k` nodes at a time.
