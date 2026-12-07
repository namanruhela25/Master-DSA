# Maximum Nesting Depth of the Parentheses

## Problem Link
🔗 [LeetCode 1614 — Maximum Nesting Depth of the Parentheses](https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/)

---

## What is this Problem?

Given a **valid parentheses string** `s`, return the **maximum nesting depth** of the parentheses.

A parentheses string is valid if:
- It is the empty string, or
- It can be written as `AB` (A concatenated with B), where A and B are valid strings, or
- It can be written as `(A)`, where A is a valid string.

The **nesting depth** is the maximum number of parentheses that are open at the same time.

**Examples:**
```
Input:  s = "(1+(2*3)+((8)/4))"
Output: 3
Explanation: The deepest nesting is in "((8)/4)" where 3 levels are open.

Input:  s = "(1)+((2))+(((3)))"
Output: 3

Input:  s = "1+(2*3)/(2-1)"
Output: 1

Input:  s = "1"
Output: 0
```

---

## The Problem Explained

We need to track how deeply nested the parentheses are. Each `(` increases the depth, each `)` decreases it. The maximum depth reached is the answer.

```
s = "(1+(2*3)+((8)/4))"
     0123456789012345678

depth: 1 1 2 2 1 1 2 3 3 2 1
max depth = 3 ✓
```

**Key idea:** Use a counter that increments on `(` and decrements on `)`. Track the maximum value of this counter.

---

## HOOK TO REMEMBER FOREVER

**"COUNTER UP ON '(', COUNTER DOWN ON ')'. MAX COUNTER = MAX DEPTH."**

Every time you see "maximum nesting depth":
- ✅ Use a counter that tracks current depth
- ✅ Increment on `(`, decrement on `)`
- ✅ Track the maximum value of the counter
- ✅ Ignore non-parenthesis characters
- ✅ O(n) time, O(1) space

---

## How It Works Step By Step

### The Strategy

```
s = "(1+(2*3)+((8)/4))"

i=0:  '(' → cnt=1, ans=1
i=1:  '1' → skip
i=2:  '+' → skip
i=3:  '(' → cnt=2, ans=2
i=4:  '2' → skip
i=5:  '*' → skip
i=6:  '3' → skip
i=7:  ')' → ans=max(2,2)=2, cnt=1
i=8:  '+' → skip
i=9:  '(' → cnt=2, ans=2
i=10: '(' → cnt=3, ans=3
i=11: '8' → skip
i=12: ')' → ans=max(3,3)=3, cnt=2
i=13: '/' → skip
i=14: '4' → skip
i=15: ')' → ans=max(3,2)=3, cnt=1
i=16: ')' → ans=max(3,1)=3, cnt=0

Return 3 ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    int maxDepth(string s) {
        int cnt = 0;
        int ans = 0;

        for(auto &el : s) {
            if(el == '(') {
                cnt++;
            } else if(el == ')') {
                ans = max(ans, cnt);
                cnt--;
            }
        }
        return ans;
    }
};
```

---

## Code Explanation

### Initialize
```cpp
int cnt = 0;  // Current depth
int ans = 0;  // Maximum depth seen
```

### Process Each Character
```cpp
for(auto &el : s) {
    if(el == '(') {
        cnt++;
    } else if(el == ')') {
        ans = max(ans, cnt);
        cnt--;
    }
}
```
- On `(`: increase depth
- On `)`: update max depth, then decrease depth
- Other characters: ignore

### Return Result
```cpp
return ans;
```

---

## Edge Cases

- **No parentheses:** `"1"` → `0`
- **Single pair:** `"()"` → `1`
- **Deeply nested:** `"((((()))))"` → `5`
- **Multiple groups:** `"()()"` → `1`
- **Mixed with other chars:** `"a(b)c"` → `1`

---

## Time Complexity

- **O(n)** where n = length of string `s`

## Space Complexity

- **O(1)** — only two integer variables

---

## References

- 🔗 [LeetCode Problem — Maximum Nesting Depth of the Parentheses](https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/)  
- 🔗 [GeeksforGeeks — Maximum Nesting Depth](https://www.geeksforgeeks.org/maximum-nesting-depth/)