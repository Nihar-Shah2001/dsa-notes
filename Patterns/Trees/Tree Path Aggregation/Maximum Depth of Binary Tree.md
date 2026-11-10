---
Pattern: Compute a node's answer from its children's answers (post-order recursion)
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

Given the root of a binary tree, return its maximum depth: the number of nodes on the longest path from the root down to a leaf.

> **Input:** the root of a binary tree (possibly empty).
> **Output:** the number of nodes on the longest root-to-leaf path.

> [!Example] Example
>Input: root = `[3, 9, 20, null, null, 15, 7]` (level order)
>Output: `3`
>Explanation: the longest path is `3 -> 20 -> 15`, which has 3 nodes.
>Input: root = `[]`
>Output: `0`

```c++
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};
```

## Clarifying questions to ask
1. Is depth counted in nodes or in edges? (Nodes, so a single node has depth `1`.)
2. What is the depth of an empty tree? (`0`.)
3. Is the tree balanced or binary-search ordered? (No guarantee, so the shape can be a chain.)
4. How large can the tree be? (This decides whether deep recursion is safe.)

> [!check] Constraints
> - The number of nodes is in `[0, 10^4]`.
> - `-100 <= Node.val <= 100`
>
> Every node must be looked at, so the target is `O(n)`. The values do not matter, only the shape.

# Optimal Approach: Depth from the children's depths

> [!Info] Algorithm
> The depth of a tree is `1` for its root plus the larger depth of its two subtrees.
> 1. If the node is `nullptr`, return `0`.
> 2. Otherwise return `1 + max(depth(left), depth(right))`.

> [!NOTE] Corretness Explanation
> **Base case.** An empty tree has no nodes, so its depth is `0`. A leaf then gets `1 + max(0, 0) = 1`, which is right.
> **Inductive step.** Assume the recursion returns the correct depth for each child subtree. A longest path from this node goes through the root and then down into exactly one subtree, so its length is `1 +` the longer of the two subtree depths.
> **Termination.** Each call moves to a smaller subtree, so the recursion ends at the null pointers below the leaves.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When the answer for a tree can be written from the answers for its left and right subtrees, return it from the recursive call. No counters, reference parameters or helper function are needed: the return value carries the state upward.
> Checklist:
> 1. Can the answer at a node be computed from the answers at its children?
> 2. What does the function return for an empty tree, so that leaves need no special case?
> 3. Does the problem need a global best (diameter, max path sum), or only the return value?

## Code:
```c++
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;                                      // an empty tree has depth 0
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(h)`: the recursion stack, where `h` is the height. That is `O(log n)` for a balanced tree and `O(n)` for a chain.
> Time Complexity: `O(n)`: each node is visited once, with `O(1)` work per node. This cannot be improved, since a method that skips a node could miss the deepest leaf.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | Empty tree (`nullptr`) | The base case returns `0`. |
> | Single node | `1 + max(0, 0) = 1`. |
> | Left chain or right chain | Depth is `n`, and the recursion is `n` deep. |
> | Perfect binary tree | Depth is `log2(n + 1)`. |
> | Deepest leaf in the right subtree only | `max` picks the right side. |

## Dry Run:
> [!Example] Example
> **Input:** `[3, 9, 20, null, null, 15, 7]`
>
> | Node | Left depth | Right depth | Returns |
> |---|---|---|---|
> | 9 | 0 | 0 | 1 |
> | 15 | 0 | 0 | 1 |
> | 7 | 0 | 0 | 1 |
> | 20 | 1 (15) | 1 (7) | 2 |
> | 3 | 1 (9) | 2 (20) | 3 |
>
> **Output:** `3`

## Possible Mistakes
- Tracking the depth in a counter passed by reference (`depth++` before the recursion, `depth--` after), plus a separate `maxdepth`. It works, but needs a helper function and a balanced increment and decrement, and a missed `depth--` breaks it. The return value does the same job.
- Updating the maximum before undoing the counter: the value compared is one off, and only the later `depth--` hides it.
- Returning `1` for the empty tree, or checking `root->left` and `root->right` separately for leaves. The null base case needs no special case for leaves.
- Counting edges instead of nodes (off by one).
- Deep recursion on a very long chain (`10^6` nodes), which can overflow the call stack. Here the nodes are limited to `10^4`.

> [!Bug] Brute Force
> There is no asymptotically slower natural version. My own version kept `depth` and `maxdepth` in reference parameters with a helper, and was correct with `O(n)` time and `O(h)` space. The saved version has the same complexity and is shorter.
> Iterative alternative: a level-order traversal with a queue, counting levels. Time `O(n)`, space `O(w)` where `w` is the maximum width, up to about `n / 2`. It avoids deep recursion.

# Related Problems/ Variants
- [x] [Maximum Depth of Binary Tree - LeetCode](https://leetcode.com/problems/maximum-depth-of-binary-tree/)
- [ ] [Minimum Depth of Binary Tree - LeetCode](https://leetcode.com/problems/minimum-depth-of-binary-tree/)
- [ ] [Balanced Binary Tree - LeetCode](https://leetcode.com/problems/balanced-binary-tree/)
- [ ] [Diameter of Binary Tree - LeetCode](https://leetcode.com/problems/diameter-of-binary-tree/)
- [ ] [Binary Tree Level Order Traversal - LeetCode](https://leetcode.com/problems/binary-tree-level-order-traversal/)
