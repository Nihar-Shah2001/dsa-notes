---
Pattern: Matching brackets with a stack
topics: "[[Stacks]]"
subtopic:
level: Easy
prerequisites:
related_concepts:
  - "[[stack]]"
next_concept:
created: 2026-10-24
updated: 2026-10-24
tags:
  - stack
  - string
  - parentheses
---
# Problem Statement

Given a string made only of the characters `(`, `)`, `[`, `]`, `{`, `}`, decide whether the brackets are balanced: every opener is closed by the same type of bracket, and closers appear in the correct order.

> **Input:** a string `s` of bracket characters.
> **Output:** `true` if `s` is balanced, otherwise `false`.

> [!Example] Example
>Input: `s = "{[]}"`
>Output: `true`
>Explanation: `[]` closes inside `{}`, so every pair is nested correctly. `"([)]"` is `false` because `)` arrives while the innermost open bracket is `[`.

## Clarifying questions to ask
1. Can the string be empty? (Treated as balanced; LeetCode guarantees length at least 1.)
2. Can it contain characters other than brackets? (No; otherwise they would be skipped.)
3. Does a closer need to match the most recent unmatched opener, or just any opener of its type? (Most recent: `"([)]"` is invalid.)

> [!check] Constraints
> - `1 <= s.length <= 10^4`
> - `s` consists only of `()[]{}`
>
> `n` is small enough for `O(n²)`, but a single pass is `O(n)` and is the target.

# Optimal Approach: Stack of expected closers

> [!Info] Algorithm
> Use a [[stack]] of characters. Scan left to right:
> 1. On an opener, push the closer it needs (`(` pushes `)`, `[` pushes `]`, `{` pushes `}`).
> 2. On a closer, return `false` if the stack is empty or `top()` differs from this character. Otherwise `pop()`.
> 3. After the scan, the string is balanced only if the stack is empty.
>
> Shortcut: an odd length can never pair up, so return `false` immediately.

> [!NOTE] Corretness Explanation
> **Definition.** A string is balanced if its brackets can be paired so that each pair is an opener followed later by its own closer, and pairs are nested, never crossing (`([)]` crosses).
>
> **Invariant.** After reading any prefix, the stack holds the closers still owed, in the order the openers appeared, with the innermost on top. Nothing else is stored.
>
> **Why it holds (induction).**
> - Start: empty prefix, empty stack.
> - Opener: it becomes the new innermost open bracket, so its closer goes on top. The invariant is kept.
> - Closer: in a balanced string it must close the innermost open bracket, since any other choice would cross the pair above it. That bracket's closer is exactly `top()`. If it matches, popping removes the bracket that was just closed. The invariant is kept.
>
> **Why `false` is final.** If a closer arrives with an empty stack, nothing is open to close it. If it differs from `top()`, it would have to close a bracket buried under the top, which makes two pairs cross. Later characters cannot change either fact, so no completion makes the string balanced.
>
> **Why the empty stack at the end is enough.** An empty stack means every opener was matched with a closer of its own type and in nested order, so the pairing exists. A non-empty stack means some opener was never closed.
>
> **Odd-length shortcut.** Every pair uses two characters, so an odd length can never be fully paired.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When I see nested pairs where the most recent unmatched item must be closed first, I should think of a stack.
> Checklist:
> 1. Is the last thing opened the first thing that must close (LIFO)?
> 2. Do I only need to remember unmatched items, not the whole prefix?
> 3. Does one left-to-right pass decide the answer?

## Code:
```c++
class Solution {
public:
    bool isValid(string s) {
        if (s.size() % 2 != 0) return false;           // odd length can never pair up
        stack<char> expected;                          // closers we still need to see
        for (char c : s) {
            if (c == '(') expected.push(')');
            else if (c == '[') expected.push(']');
            else if (c == '{') expected.push('}');
            else {
                if (expected.empty() || expected.top() != c) return false;
                expected.pop();
            }
        }
        return expected.empty();
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(n)`, worst case all openers (`"(((("`) are on the stack.
> Time Complexity: `O(n)`, one pass, each character pushed and popped at most once.

> [!Warning] Edge Cases
> | Input | Output | What it tests |
> |---|---|---|
> | `"("` | `false` | Non-empty stack at the end. |
> | `")"` | `false` | Closer with an empty stack: check `empty()` before `top()`. |
> | `"(("` | `false` | Even length but nothing closes. |
> | `"(]"` | `false` | Right count, wrong type. |
> | `"([)]"` | `false` | Right types, wrong order. |
> | `"()[]{}"` | `true` | Sequential pairs. |
> | `"{[]}"` | `true` | Nested pairs. |

## Dry Run:
> [!Example] Example
> **Input:** `"([)]"`
>
> | Step | char | action | stack (bottom to top) |
> |---|---|---|---|
> | 1 | `(` | push `)` | `)` |
> | 2 | `[` | push `]` | `) ]` |
> | 3 | `)` | `top()` is `]`, not `)` | return `false` |
>
> **Output:** `false`

## Possible Mistakes
- Comparing the closer against the closer: `c == ')' && top() == ')'` is never true for a valid string. When pushing the opener itself, compare `)` with `(`.
- Calling `top()` or `pop()` on an empty stack (UB). Check `empty()` first.
- Returning `true` after the loop without checking that the stack is empty, which accepts `"(("`.

> [!Bug] Brute Force
> Repeatedly delete the substrings `()`, `[]`, `{}` until nothing changes. Balanced if the string ends up empty. `O(n²)` time, since each pass is `O(n)` and up to `n/2` passes.
>
> My first working version pushes the opener and compares against it. Same complexity, three near-identical `else if` branches:
> ```c++
> class Solution {
> public:
>     bool isValid(string s) {
>         std::stack<char> characters;
>         for(char c: s)
>         {
>             if(c == '(' || c == '[' || c == '{') characters.push(c);
>             else
>             {
>                 if(!characters.empty())
>                 {
>                     if(c == ')' && characters.top() == '(') characters.pop();
>                     else if(c == '}' && characters.top() == '{') characters.pop();
>                     else if(c == ']' && characters.top() == '[') characters.pop();
>                     else return false;
>                 }
>                 else return false;
>             }
>         }
>
>         if (!characters.empty()) return false;
>         return true;
>     }
> };
> ```

# Related Problems/ Variants
- [x] [Valid Parentheses - LeetCode](https://leetcode.com/problems/valid-parentheses/)
- [ ] [Parenthesis Checker - GeeksforGeeks](https://www.geeksforgeeks.org/problems/parenthesis-checker2744/1)
- [x] [Balanced Parantheses! - InterviewBit](https://www.interviewbit.com/problems/balanced-parantheses/)
- [ ] [Minimum Add to Make Parentheses Valid - LeetCode](https://leetcode.com/problems/minimum-add-to-make-parentheses-valid/)
- [ ] [Valid Parenthesis String - LeetCode](https://leetcode.com/problems/valid-parenthesis-string/)
- [ ] [Longest Valid Parentheses - LeetCode](https://leetcode.com/problems/longest-valid-parentheses/)
- [x] [Generate Parentheses - InterviewBit](https://www.interviewbit.com/problems/generate-all-parentheses/)

Container note: [[stack]]
