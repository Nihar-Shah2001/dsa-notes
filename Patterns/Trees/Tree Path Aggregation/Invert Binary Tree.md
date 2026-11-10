---
Pattern: Transform every node, then recurse on both children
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

Given the root of a binary tree, invert it: swap the left and right children of every node, and return the root.

> **Input:** the root of a binary tree (possibly empty).
> **Output:** the root of the inverted tree.

> [!Example] Example
>Input: `[4, 2, 7, 1, 3, 6, 9]`
>Output: `[4, 7, 2, 9, 6, 3, 1]`
>Explanation: at every node, the two subtrees trade places, so the whole tree becomes its mirror image.

## Clarifying questions to ask
1. Can the tree be empty? (Yes. Return `nullptr`.)
2. Should I build a new tree or change the given one? (Change it in place, and return the root.)
3. Do I swap values or pointers? (Pointers. Swapping a node's two children moves whole subtrees.)
4. Is the tree balanced? (No guarantee, so the depth can reach `n`.)

> [!check] Constraints
> - The number of nodes is in `[0, 100]`.
> - `-100 <= Node.val <= 100`
>
> Every node must be touched, so the target is `O(n)`.

# Optimal Approach: Swap the children at each node

> [!Info] Algorithm
> 1. If the node is `nullptr`, return `nullptr`.
> 2. Swap the node's `left` and `right` pointers.
> 3. Invert the (now swapped) left subtree and the right subtree.
> 4. Return the node.

> [!NOTE] Corretness Explanation
> **Contract.** `invertTree(node)` turns the subtree at `node` into its mirror image, in place.
> **Base.** An empty tree is its own mirror.
> **Inductive step.** The mirror of a tree is the tree with the two subtrees swapped, each of them mirrored. The swap handles the first part. The two recursive calls, assumed correct for the smaller subtrees, handle the second.
> **Order does not matter.** Swapping before or after the recursive calls gives the same tree: both orders mirror the same two subtrees once, and a swap only exchanges which pointer holds which subtree.
> **Each node is swapped once**, because a node is the root of exactly one recursive call.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> A change applied the same way at every node of a tree, with no information needed from the children, is a recursion where you do the node's own work and then recurse on both children. The order (before or after the recursion) only matters when the work depends on the children's results.
> Checklist:
> 1. Does the node's work depend on the children's answers? (Here no.)
> 2. Is the change in place, or do I build a new tree?
> 3. What happens at a `nullptr`? (Nothing.)

## Code:
```c++
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;
        swap(root->left, root->right);          // swap first, then invert each (already swapped) subtree
        invertTree(root->left);
        invertTree(root->right);
        return root;
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(h)`: the recursion stack, where `h` is the height. That is `O(n)` for a chain and `O(log n)` for a balanced tree.
> Time Complexity: `O(n)`: each node is visited once, with an `O(1)` swap.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Empty tree | Returns `nullptr`. |
> | Single node | The swap exchanges two null pointers, which changes nothing. |
> | Left chain | Becomes a right chain of the same depth. |
> | Node with one child | The child moves to the other side, leaving the first side empty. |
> | Perfect binary tree | Every level reverses. |

## Dry Run:
> [!Example] Example
> **Input:** `[2, 1, 3]`
>
> | Call | Action | Tree after |
> |---|---|---|
> | `invert(2)` | swap children of `2` | `2` has left `3`, right `1` |
> | `invert(3)` | swap null children | unchanged |
> | `invert(1)` | swap null children | unchanged |
>
> **Output:** `[2, 3, 1]`

## Possible Mistakes
- Swapping the values instead of the pointers: it only works at the leaves and breaks the structure above them.
- Writing a manual `temp` swap, which is correct but longer. `std::swap(root->left, root->right)` does it in one line.
- Ignoring the return value from the recursive calls and relying on in-place changes. Correct here, but mixing both styles in one solution is confusing. Pick one.
- Swapping after only one of the two recursive calls, so one subtree is left uninverted.
- Deep recursion for a chain of `10^6` nodes, which can overflow the stack. The nodes are limited to 100 here.

> [!Bug] Brute Force
> There is no slower natural version. My own solution recursed on both children first and then swapped them with a `temp` pointer. It was correct with `O(n)` time and `O(h)` space. The saved version swaps first with `std::swap`, which is shorter and reads in the order "do the node's work, then recurse".
> Iterative alternative: a queue (level order) or a stack. Pop a node, swap its children, push the non-null children. Same time, `O(w)` space for a queue (the maximum width), `O(h)` for a stack, with no deep recursion.

# Related Problems/ Variants
- [x] [Invert Binary Tree - LeetCode](https://leetcode.com/problems/invert-binary-tree/)
- [ ] [Symmetric Tree - LeetCode](https://leetcode.com/problems/symmetric-tree/)
- [ ] [Same Tree - LeetCode](https://leetcode.com/problems/same-tree/)
- [ ] [Flip Equivalent Binary Trees - LeetCode](https://leetcode.com/problems/flip-equivalent-binary-trees/)
