---
Pattern: Stack with auxiliary state per element
topics: "[[Stacks]]"
subtopic:
level: Medium
prerequisites:
related_concepts:
  - "[[stack]]"
next_concept:
created: 2026-10-29
updated: 2026-10-29
tags:
  - stack
  - design
---
# Problem Statement

Design a stack that supports `push`, `pop`, `top` and retrieving the minimum element, each in constant time.

> **Input:** a sequence of operations: `push(val)`, `pop()`, `top()`, `getMin()`.
> **Output:** the result of each `top()` and `getMin()` call. `push` and `pop` return nothing.

> [!Example] Example
>Input: `push(-2), push(0), push(-3), getMin(), pop(), top(), getMin()`
>Output: `-3, 0, -2`
>Explanation: After popping `-3`, the minimum of `[-2, 0]` is `-2` again. The structure must remember the older minimum.

## Clarifying questions to ask
1. Can `pop`, `top` or `getMin` be called on an empty stack? (No, LeetCode guarantees they are not.)
2. What is the range of values? (Full 32-bit signed `int`, so arithmetic tricks can overflow.)
3. Do duplicates matter? (Yes: popping one copy of the minimum must not lose the other copy.)

> [!check] Constraints
> - `-2^31 <= val <= 2^31 - 1`
> - `pop`, `top` and `getMin` are only called on a non-empty stack
> - at most `3 * 10^4` calls
>
> `getMin` by scanning the stack is `O(n)` per call, so every operation must be `O(1)`.

# Optimal Approach: One stack and one variable (O(1) extra space)

> [!Info] Algorithm
> Keep one `stack<long long>` and one variable `mn` holding the current minimum. Each entry is either a real value or an encoded one that marks a new minimum.
> - `push(v)`: if the stack is empty, store `v` and set `mn = v`. If `v >= mn`, store `v`. If `v < mn`, store `2*v - mn` and set `mn = v`. The stored value is smaller than `v`, so it is smaller than the new `mn`, and it carries the old minimum.
> - `pop()`: read the top entry `t`. If `t < mn`, it is an encoded entry, so the minimum being removed was `mn` and the previous minimum is `2*mn - t`. Then remove the entry.
> - `top()`: if the top entry `t < mn`, the real top value is `mn`, otherwise it is `t`.
> - `getMin()`: `mn`.

> [!NOTE] Corretness Explanation
> **Invariant.** `mn` is always the minimum of the stack, and an entry is encoded exactly when it is smaller than the minimum in force at the time it is on top.
> - Push `v >= mn`: the minimum does not change and `v` is stored as is. It is not below `mn`, so it is read as a normal value.
> - Push `v < mn`: the stored value `2v - mn` is below `v` because `v < mn`, hence below the new `mn = v`, so it is recognised as encoded. It also holds the old minimum: `mn_old = 2*mn_new - stored`.
> - Pop: if the top is encoded (`t < mn`), the element being removed was the current minimum, and the previous minimum is `2*mn - t`. Otherwise the minimum is unchanged.
> - `top()` of an encoded entry is `mn`, because an entry is encoded only when its real value was the new minimum.
>
> Every operation touches only the top of the stack and `mn`, so each is `O(1)`.
>
> **Why `long long`.** `2*v - mn` can reach about `-3 * 2^31`, which overflows a 32-bit `int`.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When I see a stack that must answer a query about everything currently inside it in `O(1)`, I should think of keeping the aggregate (here the minimum) in one variable and encoding the previous aggregate into the entry that changes it.
> Checklist:
> 1. Is the query a running aggregate (min, max) over the elements currently in the stack?
> 2. Can the previous aggregate be recovered from the new aggregate and the entry that replaced it?
> 3. Does pop only need to restore the aggregate that was true before the push?

## Code:
```c++
class MinStack {
    stack<long long> st;     // real values, or encoded values (always < mn) marking a new minimum
    long long mn = 0;        // current minimum, valid only when st is non-empty
public:
    void push(int value) {
        if (st.empty()) { st.push(value); mn = value; }
        else if (value >= mn) st.push(value);
        else { st.push(2LL * value - mn); mn = value; }   // encodes the previous minimum
    }
    void pop() {
        long long t = st.top(); st.pop();
        if (t < mn) mn = 2 * mn - t;                       // decode the previous minimum
    }
    int top() { long long t = st.top(); return (int)(t < mn ? mn : t); }
    int getMin() { return (int)mn; }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Time Complexity: `O(1)` per operation.
> Space Complexity: `O(n)` for the stack itself, `O(1)` extra beyond it (one variable `mn`). Entries are `long long`, 8 bytes each.

> [!Warning] Edge Cases
> | Case | What it tests |
> |---|---|
> | First push on an empty stack | There is no previous minimum, so `mn` is set directly. |
> | Duplicate minimum: `push(-2), push(-2), pop(), getMin()` | `v >= mn` stores the copy as a normal value, so popping it leaves `mn = -2`. |
> | Popping the minimum | The encoded entry restores the previous minimum. |
> | `INT_MIN` / `INT_MAX` values | `2*v - mn` overflows `int`: use `long long`. |

## Dry Run:
> [!Example] Example
> **Input:** `push(-2), push(0), push(-3), getMin(), pop(), top(), getMin()`
>
> | Operation | stack (bottom to top) | `mn` | Returns |
> |---|---|---|---|
> | `push(-2)` | `-2` | `-2` | |
> | `push(0)` | `-2 0` | `-2` | |
> | `push(-3)` | `-2 0 -4` (stored `2*(-3) - (-2) = -4`) | `-3` | |
> | `getMin()` | same | `-3` | `-3` |
> | `pop()` | `t = -4 < -3`, so `mn = 2*(-3) - (-4) = -2`; stack `-2 0` | `-2` | |
> | `top()` | `0 >= mn`, real value | `-2` | `0` |
> | `getMin()` | same | `-2` | `-2` |

## Possible Mistakes
- A single `min` variable that is overwritten on `pop`: the previous minimum is lost.
- Missing `;` after a `struct` definition: the compiler reports "cannot be defined in the result type of a function".
- A variable declared inside the constructor (`Node* currNode` there) is not visible to the other methods. It must be a member.
- The first-push check was inverted (`if(currNode)` instead of `if(!currNode)`), so the first push dereferenced a null pointer.
- No destructor with a hand-written linked list: the remaining nodes leak.
- Storing `2*v - mn` in an `int` overflows for extreme values.

> [!Bug] Brute Force
> `getMin()` scans the whole stack: `O(n)` per call. Storing a `{value, min so far}` pair with each element (or a second stack of minimums) also gives `O(1)` time, but costs one extra value per element.
>
> My first working version used a hand-written linked list with `val`, `minval`, `next` and `previous` per node:
> ```c++
> class MinStack {
> public:
> struct Node
>     {
> int val;
> int minval = INT_MAX;
>         Node* next = nullptr;
>         Node* previous = nullptr;
>     };
>     Node* currNode = nullptr;
>
> MinStack() {
>     }
> void push(int value) {
>         Node* node = new Node;
> node -> val = value;
> if(!currNode)
>         {
> node -> minval = value;
>             currNode = node;
>         }
> else
>         {
> if(currNode -> minval > value) node -> minval = value;
> else node -> minval = currNode -> minval;
>
> node -> previous = currNode;
> currNode -> next = node;
>             currNode = node;
>         }
>     }
> void pop() {
>         Node* node = currNode;
>         currNode = currNode -> previous;
> delete node;
>     }
> int top() {
> return currNode -> val;
>     }
> int getMin() {
> return currNode -> minval;
>     }
> };
> ```
> Same `O(1)` time. It needs `new`/`delete` per element, an unused `next`, and a destructor.

# Related Problems/ Variants
- [x] [Min Stack - LeetCode](https://leetcode.com/problems/min-stack/)
- [ ] [Design a Stack that supports getMin() in O(1) time and O(1) extra space - GeeksforGeeks](https://www.geeksforgeeks.org/problems/special-stack/1)
- [ ] [Valid Parentheses - LeetCode](https://leetcode.com/problems/valid-parentheses/)
- [ ] [Simplify Path - LeetCode](https://leetcode.com/problems/simplify-path/)

Container note: [[stack]]
