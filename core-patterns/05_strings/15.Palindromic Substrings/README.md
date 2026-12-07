# Longest Palindromic Substring

## Problem Link
🔗 [LeetCode 5 — Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/)

---

## What is this Problem?

Given a string `s`, return the **longest palindromic substring** in `s`.

A **palindrome** is a string that reads the same backward as forward.

**Examples:**
```
Input:  s = "babad"
Output: "bab" or "aba"
Explanation: Both "bab" and "aba" are valid answers.

Input:  s = "cbbd"
Output: "bb"

Input:  s = "a"
Output: "a"

Input:  s = "ac"
Output: "a"
```

---

## The Problem Explained

We need to find the longest substring that is a palindrome. A palindrome reads the same forwards and backwards.

```
s = "babad"

Palindromic substrings:
"b" (len 1)
"bab" (len 3) ← longest
"aba" (len 3) ← longest
"a" (len 1)
"d" (len 1)

Longest: "bab" or "aba" ✓
```

**Key idea:** For each character, expand outward in both directions to find the longest palindrome centered at that character. Handle both odd-length and even-length palindromes.

---

## HOOK TO REMEMBER FOREVER

**"EXPAND AROUND CENTER. CHECK BOTH ODD AND EVEN LENGTH PALINDROMES."**

Every time you see "longest palindromic substring":
- ✅ For each character, try expanding as center
- ✅ Handle odd-length (center is single char) and even-length (center is between two chars)
- ✅ Track the longest palindrome found
- ✅ O(n²) time, O(1) space

---

## How It Works Step By Step

### The Strategy

```
s = "babad"

For each index i, expand around center:

i=0 ('b'):
  Odd:  l=-1, r=1 → out of bounds → "b" (len 1)
  Even: l=0, r=1 → 'b' vs 'a' → no match → "b"

i=1 ('a'):
  Odd:  l=0, r=2 → 'b' vs 'b' → match! len=3, start=0 → "bab"
        l=-1, r=3 → out of bounds → stop
  Even: l=1, r=2 → 'a' vs 'b' → no match

i=2 ('b'):
  Odd:  l=1, r=3 → 'a' vs 'a' → match! len=3, start=1 → "aba"
        l=0, r=4 → 'b' vs 'd' → no match
  Even: l=2, r=3 → 'b' vs 'a' → no match

i=3 ('a'):
  Odd:  l=2, r=4 → 'b' vs 'd' → no match → "a"
  Even: l=3, r=4 → 'a' vs 'd' → no match

i=4 ('d'):
  Odd:  l=3, r=5 → out of bounds → "d"
  Even: l=4, r=5 → out of bounds

Longest: "bab" (len 3) or "aba" (len 3) ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size();
        if(n == 1) return s;
        int max_len = 1;
        int r, l;
        int start = 0;
        
        for(int i = 0; i < n; i++) {
            // Odd length palindrome (center is single char)
            l = i - 1;
            r = i + 1;
            while(r < n && l >= 0 && s[l] == s[r]) {
                if(r - l + 1 > max_len) {
                    max_len = r - l + 1;
                    start = l;
                }
                l--;
                r++;
            }

            // Even length palindrome (center is between two chars)
            l = i;
            r = i + 1;
            while(r < n && l >= 0 && s[l] == s[r]) {
                if(r - l + 1 > max_len) {
                    max_len = r - l + 1;
                    start = l;
                }
                l--;
                r++;
            }
        }

        return s.substr(start, max_len);
    }
};
```

---

## Code Explanation

### Initialize
```cpp
int max_len = 1;
int start = 0;
```
- **`max_len`**: Length of longest palindrome found (minimum 1)
- **`start`**: Starting index of longest palindrome

### Odd-Length Palindromes
```cpp
l = i - 1;
r = i + 1;
while(r < n && l >= 0 && s[l] == s[r]) {
    if(r - l + 1 > max_len) {
        max_len = r - l + 1;
        start = l;
    }
    l--;
    r++;
}
```
- Center is at `i`, expand outward
- `l` and `r` move away from center
- If characters match, update longest

### Even-Length Palindromes
```cpp
l = i;
r = i + 1;
while(r < n && l >= 0 && s[l] == s[r]) {
    if(r - l + 1 > max_len) {
        max_len = r - l + 1;
        start = l;
    }
    l--;
    r++;
}
```
- Center is between `i` and `i+1`
- Same expansion logic

### Return Result
```cpp
return s.substr(start, max_len);
```
Extract the longest palindromic substring.

---

## Edge Cases

- **Single character:** `"a"` → `"a"`
- **Two same chars:** `"aa"` → `"aa"`
- **Two different chars:** `"ab"` → `"a"` (or "b")
- **All same:** `"aaaa"` → `"aaaa"`
- **No palindrome > 1:** `"abc"` → `"a"` (or any single char)

---

## Time Complexity

- **O(n²)** where n = length of string
- For each center (n centers), expansion can take O(n)

## Space Complexity

- **O(1)** — only a few variables

---

## References

- 🔗 [LeetCode Problem — Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/)  
- 🔗 [LeetCode Problem — Palindromic Substrings](https://leetcode.com/problems/palindromic-substrings/)