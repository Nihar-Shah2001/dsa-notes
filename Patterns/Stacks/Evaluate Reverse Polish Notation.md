---
Pattern: Operand stack for postfix evaluation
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
  - expression-evaluation
  - postfix
---
# Problem Statement

Given an arithmetic expression in Reverse Polish Notation (postfix) as an array of string tokens, evaluate it and return the result.

> **Input:** a vector of strings. Each token is an integer or one of `+`, `-`, `*`, `/`.
> **Output:** the integer value of the expression. Division truncates toward zero.

> [!Example] Example
>Input: `["4","13","5","/","+"]`
>Output: `6`
>Explanation: `13 / 5 = 2`, then `4 + 2 = 6`. In postfix an operator applies to the two values just before it.

## Clarifying questions to ask
1. Is the expression always valid? (Yes, LeetCode guarantees it.)
2. Can a token be a negative number? (Yes, `"-11"`. Do not confuse it with the operator `"-"`.)
3. How does division round? (Toward zero, which matches C++ integer division.)
4. Can there be division by zero or overflow? (No, guaranteed.)

> [!check] Constraints
> - `1 <= tokens.length <= 10^4`
> - each token is an operator or an integer in `[-200, 200]`
> - the expression is valid, there is no division by zero, and every intermediate value fits in 32-bit `int`
>
> One pass is `O(n)`, which is the target.

# Optimal Approach: Operand stack

> [!Info] Algorithm
> Scan the tokens left to right with a stack of integers.
> - Number: push it.
> - Operator: pop the right operand `b`, then overwrite the new top (the left operand `a`) with `a op b`.
>
> The answer is the single value left on the stack. An operator is recognised as a token of length 1 whose character is not a digit, so `"-11"` and `"-5"` are numbers.
>
> Use a `vector<int>` as the stack (`back`, `pop_back`) with `reserve`. Iterate tokens by `const string&` to avoid copying.

> [!NOTE] Corretness Explanation
> **Invariant.** After processing a prefix of the tokens, the stack holds the values of the complete subexpressions of that prefix that have not yet been consumed by an operator, in left-to-right order.
> - Number token: it is a complete subexpression on its own, so it is pushed on top.
> - Operator token: in postfix, its two operands are the two most recent complete subexpressions, which are the top two stack entries. The left operand is the one lower in the stack. Replacing them with `a op b` is exactly what the operator does, and the result becomes a complete subexpression. Order matters for `-` and `/`: it must be `a op b`, not `b op a`.
>
> A valid expression has exactly one complete subexpression at the end, so one value is left, and an operator never meets fewer than two values.

## Pattern Recognition
> [!Important] Recognition - Key Takeaway
> When I see an expression where an operator applies to the most recent results, I should think of a stack of operands.
> Checklist:
> 1. Is the input postfix, so operands come before their operator?
> 2. Does each operator consume the two latest values and produce one?
> 3. Is the order of the two operands important (`-`, `/`)?

## Code:
```c++
class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        vector<int> st;                                   // vector as stack: back() / pop_back()
        st.reserve(tokens.size() / 2 + 1);                // at most (n+1)/2 operands are ever pending
        for (const string& t : tokens) {                  // const& avoids copying every string
            if (t.size() == 1 && !isdigit(t[0])) {        // single non-digit char: an operator ("-5" has size 2)
                int b = st.back(); st.pop_back();
                int& a = st.back();                       // result overwrites the left operand in place
                switch (t[0]) {
                    case '+': a += b; break;
                    case '-': a -= b; break;
                    case '*': a *= b; break;
                    default:  a /= b; break;
                }
            } else {
                st.push_back(stoi(t));
            }
        }
        return st.back();
    }
};
```

## Complexity Analysis:
> [!Note] Complexity
> Time Complexity: `O(n)`, each token is handled once.
> Space Complexity: `O(n)` worst case, at most `(n+1)/2` values on the stack. The stack could be replaced by writing results back into `tokens` for `O(1)` extra space, but that changes the input and repeats `stoi`/`to_string`, so it is slower in practice.

> [!Warning] Edge Cases
> | Input | Output | What it tests |
> |---|---|---|
> | `["-5"]` | `-5` | A lone negative number is not an operator. |
> | `["3","-4","+"]` | `-1` | `"-4"` is a number. |
> | `["7","2","/"]` | `3` | Integer division. |
> | `["-7","2","/"]` | `-3` | Truncation toward zero, not floor. |
> | `["5","3","-"]` | `2` | Operand order: `5 - 3`, not `3 - 5`. |

## Dry Run:
> [!Example] Example
> **Input:** `["4","13","5","/","+"]`
>
> | token | action | stack (bottom to top) |
> |---|---|---|
> | `4` | push | `4` |
> | `13` | push | `4 13` |
> | `5` | push | `4 13 5` |
> | `/` | `b = 5`, `a = 13`, `13 / 5 = 2` | `4 2` |
> | `+` | `b = 2`, `a = 4`, `4 + 2 = 6` | `6` |
>
> **Output:** `6`

## Possible Mistakes
- Reversing the operands for `-` and `/`: the second value popped is the left operand.
- Treating `"-11"` as an operator because it starts with `-`.
- Copying every token with `for (auto token : tokens)`.
- Using floor division thinking: C++ already truncates toward zero, which is what the problem asks for.

> [!Bug] Brute Force
> Repeatedly scan for the first operator, evaluate it with the two tokens before it, and replace the three tokens by the result. Each scan and erase is `O(n)` and there are `n/2` operators, so `O(n²)`.
>
> My first working version used `stack<int>`, with two pops and one push per operator:
> ```c++
> class Solution {
> public:
> int evalRPN(vector<string>& tokens) {
>         stack<int> operandStk;
> for(auto token: tokens)
>         {
> if(token == "+" || token == "-" || token == "*" || token == "/")
>             {
> int num1 = operandStk.top();
> operandStk.pop();
> int num2 = operandStk.top();
> operandStk.pop();
> if(token == "+") operandStk.push(num2 + num1);
> else if(token == "-") operandStk.push(num2 - num1);
> else if(token == "*") operandStk.push(num2 * num1);
> else operandStk.push(num2 / num1);
>             }
> else operandStk.push(stoi(token));
>         }
>
> return operandStk.top();
>     }
> };
> ```
> Same `O(n)` time and `O(n)` space. It copies each token string and checks the operator with a chain of string comparisons.

# Related Problems/ Variants
- [x] [Evaluate Reverse Polish Notation - LeetCode](https://leetcode.com/problems/evaluate-reverse-polish-notation/)
- [ ] [Evaluation of Postfix expression - GeeksforGeeks](https://www.geeksforgeeks.org/problems/evaluation-of-postfix-expression1735/1)
- [ ] [Basic Calculator II - LeetCode](https://leetcode.com/problems/basic-calculator-ii/)
- [ ] [Basic Calculator - LeetCode](https://leetcode.com/problems/basic-calculator/)
- [ ] [Min Stack - LeetCode](https://leetcode.com/problems/min-stack/)

Container note: [[stack]], [[vector]]
