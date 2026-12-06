# Valid Anagram

## Problem Link
🔗 [LeetCode 242 — Valid Anagram](https://leetcode.com/problems/valid-anagram/)

---

## What is this Problem?

Given two strings `s` and `t`, return `true` if `t` is an **anagram** of `s`, and `false` otherwise.

An **Anagram** is a word or phrase formed by rearranging the letters of a different word or phrase, typically using all the original letters exactly once.

**Examples:**
```
Input:  s = "anagram", t = "nagaram"
Output: true

Input:  s = "rat", t = "car"
Output: false
```

---

## The Problem Explained

Two strings are anagrams if they contain the **same characters with the same frequencies**. The order doesn't matter.

```
s = "anagram" → a:3, n:1, g:1, r:1, m:1
t = "nagaram" → n:1, a:3, g:1, r:1, m:1

Same frequencies ✓ → Anagram!
```

**Key idea:** Count character frequencies in `s`, then decrement for `t`. If all counts return to 0, they're anagrams.

---

## HOOK TO REMEMBER FOREVER

**"SAME CHARACTERS, SAME FREQUENCIES = ANAGRAM."**

Every time you see "valid anagram":
- ✅ Check lengths are equal first
- ✅ Use a frequency array of size 26 (for lowercase letters)
- ✅ Increment for `s`, decrement for `t`
- ✅ If any count goes negative, return false
- ✅ O(n) time, O(1) space

---

## How It Works Step By Step

### The Strategy

```
s = "anagram", t = "nagaram"

count = [0, 0, ..., 0] (26 zeros)

Process s: count['a'-'a']++, count['n'-'a']++, ...
  count: a:3, n:1, g:1, r:1, m:1

Process t: 
  'n' → count['n']-- → 0 ✓
  'a' → count['a']-- → 2 ✓
  'g' → count['g']-- → 0 ✓
  'a' → count['a']-- → 1 ✓
  'r' → count['r']-- → 0 ✓
  'a' → count['a']-- → 0 ✓
  'm' → count['m']-- → 0 ✓

All counts are 0 → return true ✓
```

### Failure Case

```
s = "rat", t = "car"

Process s: r:1, a:1, t:1
Process t:
  'c' → count['c'] is 0 → return false ✗
```

---

## Code Full Solution

```cpp
class Solution {
public:
    bool isAnagram(string s, string t) {
        if(s.size() != t.size()) return false;
        vector<int> count(26, 0);
        for(auto &el : s) {
            count[el - 'a']++;
        }
        for(auto &el : t) {
            if(count[el - 'a'] == 0) return false;
            count[el - 'a']--;
        }
        return true;
    }
};
```

---

## Code Explanation

### Check Lengths
```cpp
if(s.size() != t.size()) return false;
```
Different lengths → cannot be anagrams.

### Count Frequencies of s
```cpp
vector<int> count(26, 0);
for(auto &el : s) {
    count[el - 'a']++;
}
```
Increment count for each character in `s`.

### Decrement for t
```cpp
for(auto &el : t) {
    if(count[el - 'a'] == 0) return false;
    count[el - 'a']--;
}
```
- If count is already 0, `t` has an extra character → not an anagram
- Otherwise, decrement the count

### Return Result
```cpp
return true;
```
All characters matched with correct frequencies.

---

## Edge Cases

- **Empty strings:** `""`, `""` → `true`
- **Single character:** `"a"`, `"a"` → `true`
- **Different lengths:** `"ab"`, `"abc"` → `false`
- **Same characters different order:** `"abc"`, `"cba"` → `true`

---

## Time Complexity

- **O(n)** where n = length of strings

## Space Complexity

- **O(1)** — fixed array of 26 elements

---

## References

- 🔗 [LeetCode Problem — Valid Anagram](https://leetcode.com/problems/valid-anagram/)