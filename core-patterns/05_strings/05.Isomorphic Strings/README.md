# Isomorphic Strings

## Problem Link
🔗 [LeetCode 205 — Isomorphic Strings](https://leetcode.com/problems/isomorphic-strings/)

---

## What is this Problem?

Given two strings `s` and `t`, determine if they are **isomorphic**.

Two strings `s` and `t` are isomorphic if the characters in `s` can be replaced to get `t`. All occurrences of a character must be replaced with another character while preserving the order of characters. No two characters may map to the same character, but a character may map to itself.

**Examples:**
```
Input:  s = "egg", t = "add"
Output: true

Input:  s = "foo", t = "bar"
Output: false

Input:  s = "paper", t = "title"
Output: true
```

---

## The Problem Explained

Two strings are isomorphic if there's a **one-to-one mapping** between characters of `s` and `t`. This means:
- Every character in `s` maps to exactly one character in `t`
- Every character in `t` is mapped from exactly one character in `s` (bijective mapping)

```
s = "egg", t = "add"
  'e' → 'a'
  'g' → 'd'
  'g' → 'd' (consistent) ✓

s = "foo", t = "bar"
  'f' → 'b'
  'o' → 'a'
  'o' → 'r' (inconsistent!) ✗
```

**Key idea:** Use two arrays to track the last seen index of each character in both strings. If the mapping is consistent, the last seen indices will match at every position.

---

## HOOK TO REMEMBER FOREVER

**"TWO-WAY MAPPING: EVERY CHAR IN S MAPS TO ONE CHAR IN T, AND VICE VERSA."**

Every time you see "isomorphic strings":
- ✅ Check that lengths are equal first
- ✅ Use two arrays to track character mappings
- ✅ Ensure no two characters map to the same character (bijective)
- ✅ O(n) time, O(1) space (fixed-size arrays)

---

## How It Works Step By Step

### The Strategy

```
s = "paper", t = "title"

Use SVal[200] and TVal[200], both initialized to -1.

i=0: s[0]='p', t[0]='t'
  SVal['p']=-1, TVal['t']=-1 → equal ✓
  SVal['p']=0, TVal['t']=0

i=1: s[1]='a', t[1]='i'
  SVal['a']=-1, TVal['i']=-1 → equal ✓
  SVal['a']=1, TVal['i']=1

... continues for all characters
Return true ✓
```

### Failure Case

```
s = "foo", t = "bar"

i=0: 'f'→'b' → SVal['f']=-1, TVal['b']=-1 ✓
i=1: 'o'→'a' → SVal['o']=-1, TVal['a']=-1 ✓
i=2: 'o'→'r' → SVal['o']=1, TVal['r']=-1 → NOT equal ✗
Return false ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    bool isIsomorphic(string s, string t) {
        int n = s.size(), m = t.size();
        if(n != m) return false;
        int i = 0;
        vector<int> SVal(200, -1);
        vector<int> TVal(200, -1);
        while(i < n) {
            if(SVal[s[i]] != TVal[t[i]]) return false;
            SVal[s[i]] = i;
            TVal[t[i]] = i;
            i++;
        }
        return true;
    }
};
```

---

## Code Explanation

### Initialize
```cpp
vector<int> SVal(200, -1);
vector<int> TVal(200, -1);
```
- **`SVal`**: Tracks last seen index of each character in `s`
- **`TVal`**: Tracks last seen index of each character in `t`
- Initialized to -1 (never seen)

### Check Mapping Consistency
```cpp
if(SVal[s[i]] != TVal[t[i]]) return false;
```
If the last seen positions don't match, the mapping is inconsistent.

### Update Last Seen
```cpp
SVal[s[i]] = i;
TVal[t[i]] = i;
```
Record the current position as the last seen index for both characters.

---

## Edge Cases

- **Different lengths:** `"ab"`, `"abc"` → `false`
- **Same string:** `"abc"`, `"abc"` → `true`
- **Single character:** `"a"`, `"b"` → `true`
- **Empty strings:** `""`, `""` → `true`

---

## Time Complexity

- **O(n)** where n = length of strings

## Space Complexity

- **O(1)** — two fixed-size arrays of 200 elements

---

## References

- 🔗 [LeetCode Problem — Isomorphic Strings](https://leetcode.com/problems/isomorphic-strings/)