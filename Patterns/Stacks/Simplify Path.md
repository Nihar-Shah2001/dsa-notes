---
Pattern: Stack of path components
topics: "[[Stacks]]"
subtopic:
level: Medium
prerequisites:
related_concepts:
  - "[[stack]]"
next_concept:
created: 2026-10-25
updated: 2026-10-25
tags:
  - stack
  - string
  - path
---
# Problem Statement

Given an absolute Unix-style file path, convert it to its simplified canonical path.

> **Input:** a string `path` starting with `/`.
> **Output:** the canonical path: starts with one `/`, directories separated by a single `/`, no trailing `/`, and no `.` or `..` components.

> [!Example] Example
>Input: `path = "/home/user/Documents/../Pictures"`
>Output: `"/home/user/Pictures"`
>Explanation: `..` goes up one level, cancelling `Documents`.

## Clarifying questions to ask
1. What do `.` and `..` mean? (`.` is the current directory, `..` is the parent.)
2. What does `..` do at the root? (Nothing, `/..` is `/`.)
3. How are repeated slashes treated? (As one slash.)
4. Is `...` a special name? (No, it is an ordinary directory name.)
5. What if nothing is left? (Return `/`.)

> [!check] Constraints
> - `1 <= path.length <= 3000`
> - `path` consists of letters, digits, `.`, `/` and `_`
> - `path` is a valid absolute path
>
> A single pass is `O(n)`, which is the target.

# Optimal Approach: Use the output prefix as the stack (in place)

> [!Info] Algorithm
> The stack of directory names is stored in the output itself: `path[0..w)` always holds the canonical path of the components read so far, written as `/name/name/...`. The result is never longer than the input, so it can be built in the same string.
>
> ```
> w = 0; i = 0
> while i < n:
>     skip all '/' at i
>     component = path[start .. i), where i stops at the next '/' or the end
>     if component is empty:        stop          (only trailing slashes were left)
>     if component == ".":          continue
>     if component == "..":
>         while w > 0 and path[--w] != '/': pass   (pop: move w back to the '/' before the last name)
>         continue
>     path[w++] = '/'
>     copy component to path[w .. w + len), w += len
> if w == 0: return "/"
> return path[0..w)
> ```
> Popping with `..` only moves `w` back to the last `/`, which removes the deepest directory. Nothing is erased, later writes overwrite it.

> [!NOTE] Corretness Explanation
> **Goal.** The canonical path is the list of directory names you end up inside, from the root downward, with no `.`, no `..` and no empty names.
>
> **Invariant.** After processing the first `k` components, `path[0..w)` is exactly the canonical path of those components: `/d1/d2/.../dm` with the deepest directory last, or empty for the root.
>
> **Why it holds (induction on the components).**
> - Start: no components, `w = 0`, the root.
> - Empty component (from `//` or a trailing `/`) or `.`: the location is unchanged, so skipping keeps the invariant.
> - `..`: moves to the parent, which means removing the deepest directory. Because every name is stored as `/name`, the last `/` in `path[0..w)` starts the deepest name, and moving `w` back to it removes exactly that name. If `w` is already `0` (the root) the loop does nothing, which is correct since `/..` is `/`.
> - Any other name (including `...`): it enters a new directory one level deeper, so `/name` is appended at `w`.
>
> **Why the in-place writes are safe.** Claim: when a component starting at `start` is about to be written, `w <= start - 1`. Initially `w = 0` and `start >= 1`, because the path begins with `/`. Writing a kept component of length `len` makes the new `w` at most `(start - 1) + 1 + len = i`, the end of that component. The next component starts after at least one more `/`, at `start' >= i + 1`, so `w <= start' - 1` again. Skipped and popped components never increase `w`. So every write goes to a position at or before the one being read, and copying forward never overwrites an unread character.
>
> **Why the output is canonical.** `path[0..w)` contains only real names, each with a single `/` in front. So there are no `.`, `..`, empty names, repeated slashes or trailing slash. An empty prefix is the root, so the answer is `/`.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When I see operations that undo the most recent step, I should think of a stack. If the stack's contents are exactly the output, and the output is never longer than the input, the output buffer itself can be the stack.
> Checklist:
> 1. Does a token cancel the latest remembered item (`..` removes the last directory)?
> 2. Is the final answer just the stack read bottom to top?
> 3. Can the result never exceed the input, so writes stay behind reads?

## Code:
```c++
string simplifyPath(string path) {
    int n = path.size(), w = 0, i = 0;
    while (i < n) {
        while (i < n && path[i] == '/') ++i;               // skip slashes
        int start = i;
        while (i < n && path[i] != '/') ++i;               // component is path[start, i)
        int len = i - start;
        if (len == 0) break;                               // only trailing slashes were left
        if (len == 1 && path[start] == '.') continue;
        if (len == 2 && path[start] == '.' && path[start + 1] == '.') {
            while (w > 0 && path[--w] != '/') {}           // pop: move w back to the '/' before the last name
            continue;
        }
        path[w++] = '/';
        for (int k = start; k < i; ++k) path[w++] = path[k];   // w <= k always, so copying forward is safe
    }
    if (w == 0) return "/";
    path.resize(w);
    return path;
}
```

## Complexity Analysis:
> [!Note] Complexity
> Space Complexity: `O(1)` extra, the work is done inside the parameter `path`.
> Time Complexity: `O(n)`, each character is read once and written at most once. No `stringstream` and no per-component string copies.

> [!Warning] Edge Cases
> | Input | Output | What it tests |
> |---|---|---|
> | `"/"` | `"/"` | Nothing is written, so `w == 0` gives `/`. |
> | `"/../"` | `"/"` | `..` at the root: the pop loop does not run when `w == 0`. |
> | `"/home//foo/"` | `"/home/foo"` | Repeated and trailing slashes are skipped. |
> | `"/.../a/../b/"` | `"/.../b"` | `...` is a normal name, not `.` or `..`. |
> | `"/a/./b/../../c/"` | `"/c"` | Several `..` in a row, then a write over the popped area. |

## Dry Run:
> [!Example] Example
> **Input:** `"/a/./b/../../c/"`
>
> | component | action | `w` | `path[0..w)` |
> |---|---|---|---|
> | `a` | write `/a` | 2 | `/a` |
> | `.` | skip | 2 | `/a` |
> | `b` | write `/b` | 4 | `/a/b` |
> | `..` | `w` back to the `/` before `b` | 2 | `/a` |
> | `..` | `w` back to the `/` before `a` | 0 | (empty) |
> | `c` | write `/c` | 2 | `/c` |
> | (trailing `/`) | empty component, stop | 2 | `/c` |
>
> **Output:** `"/c"`

## Possible Mistakes
- Treating `...` as special. Only exactly `.` and `..` are.
- Popping an empty stack on `..` at the root (UB). Guard with `empty()`.
- Returning an empty string instead of `/` when nothing is left.
- Leaving a trailing `/`, or a leading `//` when joining.
- Forgetting that `w` must stay at or behind the read position: copying a component to a position ahead of it overwrites unread characters.
- Looping `while (path[--w] != '/')` without the `w > 0` guard reads before the start of the string.

> [!Bug] Brute Force
> Repeatedly delete `//`, `/./` and `/dir/../` patterns from the string until nothing changes. Each pass is `O(n)` and up to `n` passes are possible, so `O(n²)`.
>
> My first working version builds each component by hand and then needs a second stack to reverse the result. Same complexity, more code:
> ```c++
> class Solution {
> public:
>     string simplifyPath(string path) {
>         std::stack<string> simplifiedPath;
>         int i = 1;
>         for(int i = 1; i < path.size(); i++)
>         {
>             if(path[i] == '/') continue;
>             string currDir;
>             while(i < path.size() && path[i]!= '/')
>             {
>                 currDir += path[i];
>                 i++;
>             }
>             i--;
>
>             if(currDir == ".") continue;
>             else if(currDir == "..")
>             {
>                 if(!simplifiedPath.empty()) simplifiedPath.pop();
>             }
>             else simplifiedPath.push(currDir);
>         }
>
>         if(simplifiedPath.empty()) return "/";
>         stack<string> reversePath;
>         while(!simplifiedPath.empty())
>         {
>             reversePath.push(simplifiedPath.top());
>             simplifiedPath.pop();
>         }
>         string finalPath;
>         while(!reversePath.empty())
>         {
>             finalPath += '/';
>             finalPath += reversePath.top();
>             reversePath.pop();
>         }
>         return finalPath;
>     }
> };
> ```

# Related Problems/ Variants
- [x] [Simplify Path - LeetCode](https://leetcode.com/problems/simplify-path/)
- [ ] [Simplify Directory Path - InterviewBit](https://www.interviewbit.com/problems/simplify-directory-path/)
- [ ] [Valid Parentheses - LeetCode](https://leetcode.com/problems/valid-parentheses/)
- [ ] [Evaluate Reverse Polish Notation - LeetCode](https://leetcode.com/problems/evaluate-reverse-polish-notation/)
- [ ] [Decode String - LeetCode](https://leetcode.com/problems/decode-string/)

Container note: [[stack]]
