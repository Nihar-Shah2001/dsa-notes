---
Pattern: Recurse on two trees in lockstep, with crossed children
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

Given the root of a binary tree, decide whether it is a mirror image of itself, that is, symmetric around its centre.

> **Input:** the root of a binary tree (possibly empty).
> **Output:** `true` if the left subtree is the mirror image of the right subtree, otherwise `false`.

> [!Example] Example
>Input: `[1, 2, 2, 3, 4, 4, 3]`
>Output: `true`
>Input: `[1, 2, 2, null, 3, null, 3]`
>Output: `false`
>Explanation: both `2` nodes have their only child on the same (right) side, so the two sides are not mirrors.

## Clarifying questions to ask
1. Can the tree be empty? (Yes. It is symmetric.)
2. Does symmetry need equal values or equal shape? (Both: the shapes must mirror and the values at mirrored positions must match.)
3. Must the root have two children? (No. A single node is symmetric.)
4. How deep can the tree be? (Decides whether recursion is safe.)

> [!check] Constraints
> - The number of nodes is in `[1, 1000]`.
> - `-100 <= Node.val <= 100`
>
> Every node must be looked at, so the target is `O(n)`.

# Optimal Approach: Compare the left and right subtrees as mirrors

> [!Info] Algorithm
> A tree is symmetric when its left subtree is a mirror of its right subtree. Two trees `a` and `b` are mirrors when:
> 1. If either is `nullptr`, they are mirrors only if both are `nullptr` (`a == b`).
> 2. Otherwise the roots hold the same value, the left child of `a` mirrors the right child of `b`, and the right child of `a` mirrors the left child of `b`.
>
> The answer is `true` for an empty tree, and otherwise `isMirror(root->left, root->right)`.

> [!NOTE] Corretness Explanation
> **Contract.** `isMirror(a, b)` is `true` iff the subtree at `a` equals the reflection of the subtree at `b`.
> **Base.** Two empty trees are mirrors. An empty tree and a non-empty one are not.
> **Inductive step.** Reflecting a tree swaps its two children and reflects each. So `a` mirrors `b` exactly when the roots have equal values, `a`'s left subtree mirrors `b`'s right subtree, and `a`'s right subtree mirrors `b`'s left subtree. The recursion assumes the contract for the smaller pairs.
> **Difference from Same Tree.** The only change is crossing the children: `(a->left, b->right)` and `(a->right, b->left)`.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> A symmetry or equality check between two parts of a tree is a recursion on a pair of nodes. Decide how the pair's children pair up (straight for equality, crossed for a mirror).
> Checklist:
> 1. What is the state: a pair of nodes?
> 2. How do the children pair up: same side or opposite side?
> 3. Is the root itself a special case? (A mirror check starts from the root's two children.)

## Code:
```c++
class Solution {
public:
    bool isSymmetric(TreeNode* root) {
        return !root || isMirror(root->left, root->right);
    }

private:
    static bool isMirror(TreeNode* a, TreeNode* b) {
        if (!a || !b) return a == b;                                          // both null: mirror; exactly one null: not
        return a->val == b->val && isMirror(a->left, b->right) && isMirror(a->right, b->left);
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(h)`: the recursion stack, where `h` is the height. That is `O(n)` for a chain.
> Time Complexity: `O(n)`: each node appears in exactly one pair, and the recursion stops at the first mismatch.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Empty tree | Returns `true`. |
> | Single node | Both children are `nullptr`, so `true`. |
> | Root with one child | `nullptr` against a node: `false`. |
> | Same values, wrong shape (`[1, 2, 2, null, 3, null, 3]`) | The pair `(nullptr, 3)` fails. |
> | Same shape, one different value | The value comparison fails. |
> | Repeated values (all `1`) | Handled, because comparison is positional. |

## Dry Run:
> [!Example] Example
> **Input:** `[1, 2, 2, 3, 4, 4, 3]`
>
> | Call `isMirror(a, b)` | Check | Next pairs |
> |---|---|---|
> | `(2, 2)` | values equal | `(3, 3)` and `(4, 4)` |
> | `(3, 3)` | values equal | both children null: `true` |
> | `(4, 4)` | values equal | both children null: `true` |
>
> **Output:** `true`

## Possible Mistakes
- Pairing the children the same way as in Same Tree (`a->left` with `b->left`). That checks that the two sides are identical, not mirrored.
- Calling `isMirror(root, root)` to avoid the root special case. It works, but compares every pair twice, doubling the work.
- Comparing the inorder lists of the two sides without null markers: wrong for different shapes with equal values.
- Dereferencing `a->val` before the null check.
- Forgetting the empty tree. With the `!root ||` guard it returns `true` without a special branch.

> [!Bug] Brute Force
> Invert one subtree (as in Invert Binary Tree) and compare it with the other using Same Tree. Correct, but it changes the tree, or needs a copy, and takes two passes.
> My own solution had this same recursion, with an `if (!root) return true;` line and a public helper with two separate `if` statements. It was already `O(n)` time and `O(h)` space. The saved version is the same idea, tidied.
> Iterative alternative: a queue that holds pairs `(a, b)`. Pop a pair, compare, and push `(a->left, b->right)` and `(a->right, b->left)`. Same time, no deep recursion, `O(w)` space.

# Related Problems/ Variants
- [x] [Symmetric Tree - LeetCode](https://leetcode.com/problems/symmetric-tree/)
- [ ] [Same Tree - LeetCode](https://leetcode.com/problems/same-tree/)
- [ ] [Invert Binary Tree - LeetCode](https://leetcode.com/problems/invert-binary-tree/)
- [ ] [Subtree of Another Tree - LeetCode](https://leetcode.com/problems/subtree-of-another-tree/)
- [ ] [Flip Equivalent Binary Trees - LeetCode](https://leetcode.com/problems/flip-equivalent-binary-trees/)
