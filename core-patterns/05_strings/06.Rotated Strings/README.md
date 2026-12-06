# Rotate String

## Problem Link
🔗 [LeetCode 796 — Rotate String](https://leetcode.com/problems/rotate-string/)

---

## What is this Problem?

Given two strings `s` and `goal`, return `true` if and only if `s` can become `goal` after some number of **shifts** on `s`.

A **shift** on `s` consists of moving the leftmost character of `s` to the rightmost position.

**Examples:**
```
Input:  s = "abcde", goal = "cdeab"
Output: true
Explanation: After 2 shifts: "abcde" → "bcdea" → "cdeab" ✓

Input:  s = "abcde", goal = "abced"
Output: false
```

---

## The Problem Explained

A string rotation means taking some prefix of the string and moving it to the end. If `s` can be rotated to form `goal`, then `goal` must be a substring of `s + s`.

```
s = "abcde"
s + s = "abcdeabcde"

goal = "cdeab" is a substring of "abcdeabcde" ✓
goal = "abced" is NOT a substring ✗
```

**Key idea:** If `goal` is a rotation of `s`, then `goal` will appear as a contiguous substring in `s + s`.

---

## HOOK TO REMEMBER FOREVER

**"IF GOAL IS A ROTATION OF S, THEN GOAL IS A SUBSTRING OF S+S."**

Every time you see "rotate string":
- ✅ Check that lengths are equal first
- ✅ Check if `goal` is a substring of `s + s`
- ✅ O(n) time using built-in find
- ✅ One-liner solution!

---

## How It Works Step By Step

### The Strategy

```
s = "abcde", goal = "cdeab"

1. Check lengths: 5 == 5 ✓
2. s + s = "abcdeabcde"
3. Is "cdeab" in "abcdeabcde"? YES → return true ✓
```

### Failure Case

```
s = "abcde", goal = "abced"

1. Check lengths: 5 == 5 ✓
2. s + s = "abcdeabcde"
3. Is "abced" in "abcdeabcde"? NO → return false ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    bool rotateString(string s, string goal) {
        if(s.size() != goal.size()) return false;
        return (s + s).find(goal) != string::npos;
    }
};
```

---

## Code Explanation

### Check Lengths
```cpp
if(s.size() != goal.size()) return false;
```
If lengths differ, `goal` cannot be a rotation of `s`.

### Check Substring
```cpp
return (s + s).find(goal) != string::npos;
```
- Concatenate `s` with itself
- Check if `goal` is a substring
- `find()` returns `string::npos` if not found

---

## Edge Cases

- **Empty strings:** `""`, `""` → `true`
- **Same string:** `"abc"`, `"abc"` → `true` (0 rotations)
- **Different lengths:** `"abc"`, `"abcd"` → `false`
- **Single character:** `"a"`, `"a"` → `true`

---

## Time Complexity

- **O(n)** where n = length of string `s`
- `find()` uses efficient substring search

## Space Complexity

- **O(n)** for the concatenated string `s + s`

---

## References

- 🔗 [LeetCode Problem — Rotate String](https://leetcode.com/problems/rotate-string/)