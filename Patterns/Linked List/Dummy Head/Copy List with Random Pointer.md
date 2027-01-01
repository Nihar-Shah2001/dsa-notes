---
Pattern: Interleave each copy next to its original (no lookup table)
topic: Linked List
subtopic: "[[Dummy Head]]"
level: Medium
prerequisites:
  - "[[unordered_map]]"
related_concepts:
  - "[[unordered_map]]"
  - "[[Add Two Numbers]]"
next_concept:
created: 2026-11-12
updated: 2026-11-12
tags:
  - linked-list
  - deep-copy
  - hashing
---
# Problem Statement

A linked list has, for each node, a `next` pointer and an extra `random` pointer that may point to any node in the list or be `nullptr`. Build a deep copy: new nodes with the same values, where each new node's `next` and `random` point to new nodes, never to the original ones.

> **Input:** the head of such a list (possibly empty).
> **Output:** the head of the copied list.

> [!Example] Example
>Input: nodes `A -> B -> C` with `A.random = C`, `B.random = A`, `C.random = nullptr`.
>Output: new nodes `A' -> B' -> C'` with `A'.random = C'`, `B'.random = A'`, `C'.random = nullptr`.

```c++
class Node {
public:
    int val;
    Node* next;
    Node* random;
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
```

## Clarifying questions to ask
1. Can the list be empty? (Yes. Return `nullptr`.)
2. Can `random` be `nullptr`? (Yes.)
3. Can `random` point to the node itself, or to an earlier or later node? (Any node of the list.)
4. Must the original list stay unchanged afterwards? (Yes. Any temporary change must be undone.)
5. Is there a default constructor for `Node`? (No, only `Node(int)`, so `new Node()` does not compile.)

> [!check] Constraints
> - `0 <= n <= 1000`
> - `-10^4 <= Node.val <= 10^4`
> - `random` is `nullptr` or points to a node in the list.
>
> I recall these limits from memory (confidence medium). The target is `O(n)` time. A solution that rescans the list for each `random` is `O(n^2)`.

# Optimal Approach: Weave the copies into the original list

> [!Info] Algorithm
> 1. **Weave.** For each original node `X`, create `X'` with the same value and insert it right after `X`: `A -> A' -> B -> B' -> C -> C'`.
> 2. **Set `random`.** For each original `X` with a non-null `X->random`, set `X'->random = X->random->next`. The node after `X->random` is its copy.
> 3. **Unweave.** Walk the originals again: restore `X->next = X'->next` (the next original), and set `X'->next` to the next original's copy.
> 4. Return `head->next` (taken before the unweave).

> [!NOTE] Corretness Explanation
> **Reaching a copy in one hop.** After step 1, the copy of any original node `X` is `X->next`. That replaces a hash map `original -> copy`, stored inside the list itself.
> **Random pointers.** `X->random = Y` means `X'->random` must be `Y'`, which is `Y->next`. This is valid for every `Y`, including nodes before or after `X`, because all copies exist after step 1.
> **Null.** If `X->random` is `nullptr`, the copy's `random` stays `nullptr` (the constructor already set it), so the check `if (X->random)` is enough.
> **Restoring.** In step 3, for each original `p` with copy `c = p->next`: `p->next = c->next` puts the next original back, and `c->next = (c->next ? c->next->next : nullptr)` links the copy to the next original's copy. The next original's `next` has not yet been changed when we read it, so nothing is lost. The last copy ends with `nullptr`.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When you need a lookup "original object -> its copy" for a structure with extra pointers, either store it in a hash map (`O(n)` space), or store each copy next to its original so that the original's own pointer leads to it (`O(1)` extra space, but the structure is temporarily changed and must be restored).
> Checklist:
> 1. What lookup do I need, and what is the cheapest place to store it?
> 2. Can every needed copy exist before the pointers that refer to them are set? (Create first, link second.)
> 3. If I temporarily change the input, do I restore every pointer I touched, in an order that loses nothing?

## Code:
```c++
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;
        for (Node* p = head; p; p = p->next->next) {          // weave: A -> A' -> B -> B' -> ...
            Node* copy = new Node(p->val);
            copy->next = p->next;
            p->next = copy;
        }
        for (Node* p = head; p; p = p->next->next)            // A'.random = (A.random)'
            if (p->random) p->next->random = p->random->next;
        Node* copyHead = head->next;
        for (Node* p = head; p; p = p->next) {                // unweave, restoring the original list
            Node* copy = p->next;
            p->next = copy->next;
            copy->next = copy->next ? copy->next->next : nullptr;
        }
        return copyHead;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)` extra, apart from the `n` new nodes that the answer needs.
> Time Complexity: `O(n)`: three passes, each `O(1)` work per node, and no hashing (so no worst-case hash cost).

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Empty list | Returns `nullptr` before any dereference. |
> | One node | Woven to `A -> A'`, then unwoven. |
> | `random` to itself | `A'.random = A->next = A'`. |
> | `random` to an earlier or later node | Both work, because all copies exist before step 2. |
> | All `random` are `nullptr` | Step 2 does nothing. |
> | The original list is intact afterwards | The unweave restores every `next`. |

## Dry Run:
> [!Example] Example
> **Input:** `A -> B`, with `A.random = B`, `B.random = nullptr`
>
> | Step | List state |
> |---|---|
> | After weave | `A -> A' -> B -> B'` |
> | Random: `A.random = B`, so `A'.random = B->next = B'` | `A'.random = B'` |
> | Random: `B.random = nullptr` | `B'.random` stays `nullptr` |
> | Unweave `A`: `copy = A'`, `A->next = B`, `A'->next = B'` | `A -> B` and `A' -> B'` |
> | Unweave `B`: `copy = B'`, `B->next = nullptr`, `B'->next = nullptr` | done |
>
> **Output:** `A' -> B'`, with `A'.random = B'`.

## Possible Mistakes
- `new Node()` with no argument: this `Node` has only `Node(int)`, so it does not compile. Pass a value.
- Scanning the original list from the head to find where `p->random` points, for every node: `O(n^2)`.
- Setting `random` while creating the copies, in a single pass: a `random` that points to a later node has no copy yet.
- Keeping two structures for the same lookup (a map to an index and a vector of copies) when one map from original to copy is enough.
- Leaving unused variables after a refactor (a counter and an unused vector).
- Forgetting `if (p->random)` before `p->random->next`: a null dereference.
- Unweaving in the wrong order, or setting `copy->next` before `p->next`, and losing the pointer to the next original.
- Returning the original list woven, because the unweave was skipped.

> [!Bug] Brute Force
> My first solution copied the list, then for each node scanned the original list from the head to find the `random` target, counting steps in the copy list in parallel. It was correct with `O(1)` extra space but `O(n^2)` time.
> My second solution used `unordered_map<Node*, Node*>` from original to copy, filled while copying, then read to set `random`. It is `O(n)` expected time and `O(n)` extra space, and it is the version to use if the input must never be modified. Written cleanly, it has two passes: one to create the copies and fill the map, one to set `next` and `random` through the map.
> The saved solution is `O(n)` time and `O(1)` extra space, at the cost of temporarily changing the input.

# Related Problems/ Variants
- [x] [Copy List with Random Pointer - LeetCode](https://leetcode.com/problems/copy-list-with-random-pointer/)
- [ ] [Clone Graph - LeetCode](https://leetcode.com/problems/clone-graph/)
- [ ] [Add Two Numbers - LeetCode](https://leetcode.com/problems/add-two-numbers/)
- [ ] [Linked List Cycle - LeetCode](https://leetcode.com/problems/linked-list-cycle/)
- Variant: Clone Graph uses the same "original -> copy" lookup with a hash map (a graph has no way to hide the copy inside the original), and a traversal instead of a list walk.

Container note: [[unordered_map]]
