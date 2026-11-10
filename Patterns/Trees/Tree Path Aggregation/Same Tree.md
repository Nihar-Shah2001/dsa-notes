---
Pattern: Recurse on two trees in lockstep
topic: Trees
subtopic: "[[Tree Path Aggregation]]"
level: Easy
prerequisites:
related_concepts:
next_concept:
created: 2026-11-09
updated: 2026-11-09
tags:
  - tree
  - recursion
  - dfs
---
# Problem Statement

Given the roots of two binary trees `p` and `q`, decide whether they are the same: they have the same structure, and the nodes at matching positions have the same value.

> **Input:** two binary tree roots, either of which may be empty.
> **Output:** `true` if the trees are identical, otherwise `false`.

> [!Example] Example
>Input: `p = [1, 2, 3]`, `q = [1, 2, 3]`
>Output: `true`
>Input: `p = [1, 2]`, `q = [1, null, 2]`
>Output: `false`
>Explanation: the single child is on a different side.

## Clarifying questions to ask
1. Can either tree be empty? (Yes. Two empty trees are the same.)
2. Can node values repeat? (Yes, which rules out comparing traversal lists.)
3. Does the shape matter, or only the values? (Both.)
4. Do I compare by value or by pointer? (By value, at matching positions.)

> [!check] Constraints
> - The number of nodes in each tree is in `[0, 100]`.
> - `-10^4 <= Node.val <= 10^4`
>
> Both trees must be looked at, so the target is `O(n)`.

# Optimal Approach: Compare the two roots, then recurse on both pairs of children

> [!Info] Algorithm
> `isSameTree(p, q)` is `true` exactly when:
> 1. If either node is `nullptr`, the trees are the same only if both are `nullptr`. Return `p == q`.
> 2. Otherwise the values must match, and `isSameTree(p->left, q->left)` and `isSameTree(p->right, q->right)` must both be true.

> [!NOTE] Corretness Explanation
> **Contract.** `isSameTree(p, q)` is `true` iff the subtrees rooted at `p` and `q` have the same shape and values.
> **Base.** Two empty trees are equal. An empty tree and a non-empty one differ, because one has a node where the other has none.
> **Inductive step.** Two non-empty trees are equal exactly when their roots hold the same value and their left subtrees are equal and their right subtrees are equal. The recursion assumes the contract for the smaller children, so the result holds for the roots.
> **Short-circuit.** `&&` stops at the first mismatch, and the null check happens before any `->val`, so there is no null dereference.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> Comparing two trees, or checking a property of a tree against another tree, is a recursion on a pair of nodes. The state is the pair `(p, q)`, the choices are the two pairs of children, and the combine step is AND.
> Checklist:
> 1. What is the state: one node or two?
> 2. Which `nullptr` combinations are base cases? (Both null, or exactly one null.)
> 3. Do I need the shape too, not only the values? Then null must be compared as well.

## Code:
```c++
class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        if (!p || !q) return p == q;                      // both null: same; exactly one null: different
        return p->val == q->val && isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(min(h_p, h_q))`: the recursion depth stops where the shorter path ends. That is `O(n)` for a chain.
> Time Complexity: `O(min(n, m))`, where `n` and `m` are the tree sizes: the recursion stops at the first mismatch, and a size difference is found before either tree is fully visited. In the worst case, when the trees are equal, every node is visited once.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Both empty | `p == q` is `true`. |
> | One empty, one not | `p == q` is `false`. |
> | Same values, different shape (`[1, 2]` vs `[1, null, 2]`) | The null child on the other side makes the pair `(2, nullptr)` mismatch. |
> | Same shape, one value different | The `p->val == q->val` check fails. |
> | Repeated values | Handled, because comparison is positional. |

## Dry Run:
> [!Example] Example
> **Input:** `p = [1, 2]`, `q = [1, null, 2]`
>
> | Call `(p, q)` | Check | Result |
> |---|---|---|
> | `(1, 1)` | not null, values equal | go to children |
> | `(2, nullptr)` on the left | one null | `false` |
>
> The `&&` stops there, so the right pair `(nullptr, 2)` is never evaluated. **Output:** `false`

## Possible Mistakes
- Comparing the preorder and inorder lists of the two trees. With distinct values that identifies a tree, but with duplicate values two different trees can share both lists: `[1, 1]` (left child) and `[1, null, 1]` (right child) both give preorder `[1, 1]` and inorder `[1, 1]`. Also costs `O(n + m)` extra space.
- Writing the "exactly one null" case as a longer `||` of two `&&` conditions. `p == q` after the first null check says the same thing.
- Checking `p->val` before the null check, which dereferences a null pointer.
- Treating two empty trees as different.
- Returning after comparing only the left subtree.

> [!Bug] Brute Force
> Serialize both trees, including null markers (such as `1,2,#,#,3,#,#`), and compare the strings. Correct for all values, `O(n + m)` time and space.
> My first version compared the preorder and inorder vectors without null markers, which fails for duplicate values. My second version was the recursion above with the null cases written as two separate `if` lines.
> Iterative alternative: push node pairs on a stack or queue and compare each pair. Same time, `O(w)` or `O(h)` space, with no deep recursion.

# Related Problems/ Variants
- [x] [Same Tree - LeetCode](https://leetcode.com/problems/same-tree/)
- [ ] [Symmetric Tree - LeetCode](https://leetcode.com/problems/symmetric-tree/)
- [ ] [Subtree of Another Tree - LeetCode](https://leetcode.com/problems/subtree-of-another-tree/)
- [ ] [Invert Binary Tree - LeetCode](https://leetcode.com/problems/invert-binary-tree/)
- [ ] [Construct Binary Tree from Preorder and Inorder Traversal - LeetCode](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/)
