# String to Integer (atoi)

## Problem Link
🔗 [LeetCode 8 — String to Integer (atoi)](https://leetcode.com/problems/string-to-integer-atoi/)

---

## What is this Problem?

Implement the `myAtoi(string s)` function, which converts a string to a 32-bit signed integer.

The algorithm for `myAtoi(string s)` is as follows:

1. **Whitespace:** Ignore any leading whitespace (`' '`).
2. **Signedness:** Determine the sign by checking if the next character is `'-'` or `'+'`, assuming positivity if neither present.
3. **Conversion:** Read in next the characters until the next non-digit character or the end of the input is reached. The rest of the string is ignored.
4. **Rounding:** If no digits were read, then the result is 0. If the integer is out of the 32-bit signed integer range `[-2^31, 2^31 - 1]`, then round the integer to remain in the range. Specifically, integers less than `-2^31` should be rounded to `-2^31`, and integers greater than `2^31 - 1` should be rounded to `2^31 - 1`.

**Examples:**
```
Input:  s = "42"
Output: 42

Input:  s = "   -42"
Output: -42

Input:  s = "4193 with words"
Output: 4193

Input:  s = "words and 987"
Output: 0

Input:  s = "-91283472332"
Output: -2147483648
Explanation: The number "-91283472332" is out of the range of a 32-bit signed integer.
Thefore INT_MIN (-2^31) is returned.
```

---

## The Problem Explained

We need to parse a string and extract an integer from it, following specific rules about whitespace, signs, and digit conversion. We also need to handle overflow by clamping to INT_MIN/INT_MAX.

```
s = "   -42"

Step 1: Skip leading spaces → i=3
Step 2: Check sign → '-', sign=-1, i=4
Step 3: Read digits → "42" → ans=42
Step 4: Apply sign → -42

Result: -42 ✓
```

**Key idea:** Skip whitespace, handle sign, read digits, clamp to 32-bit range.

---

## HOOK TO REMEMBER FOREVER

**"SKIP SPACES, CHECK SIGN, READ DIGITS, CLAMP TO RANGE."**

Every time you see "string to integer (atoi)":
- ✅ Skip leading whitespace
- ✅ Check for '+' or '-' sign
- ✅ Read digits until non-digit
- ✅ Clamp to [INT_MIN, INT_MAX]
- ✅ Return 0 if no digits found
- ✅ O(n) time, O(1) space

---

## How It Works Step By Step

### The Strategy

```
s = "4193 with words"

i=0: '4' is digit → not space, not sign
Skip whitespace: i stays 0 (no leading spaces)
Sign: s[0]='4' is not '-' or '+' → sign=1
Read digits:
  i=0: '4' → ans = 0*10 + 4 = 4
  i=1: '1' → ans = 4*10 + 1 = 41
  i=2: '9' → ans = 41*10 + 9 = 419
  i=3: '3' → ans = 419*10 + 3 = 4193
  i=4: ' ' → stop

Return 4193 * 1 = 4193 ✓
```

### Overflow Handling

```
s = "-91283472332"

ans builds up: 9, 91, 912, 9128, 91283, 912834, 9128347, ...
When ans * sign exceeds INT_MIN → return INT_MIN
```

---

## Code Full Solution

```cpp
class Solution {
public:
    int myAtoi(string s) {
        int i = 0;
        int n = s.size();
        long ans = 0;
        int sign = 1;

        // Skip leading spaces
        while(s[i] == ' ' && i < n) {
            i++;
        }

        // Check sign
        if(s[i] == '-') {
            sign = -1;
            i++;
        } else if(s[i] == '+') {
            i++;
        }

        // Read digits
        while(i < n && isdigit(s[i])) {
            ans = ans * 10 + (s[i] - '0');
            if(ans * sign >= INT_MAX) return INT_MAX;
            if(ans * sign <= INT_MIN) return INT_MIN;
            i++;
        }

        return (int)ans * sign;
    }
};
```

---

## Code Explanation

### Skip Leading Spaces
```cpp
while(s[i] == ' ' && i < n) {
    i++;
}
```
Skip all leading whitespace.

### Check Sign
```cpp
if(s[i] == '-') {
    sign = -1;
    i++;
} else if(s[i] == '+') {
    i++;
}
```
Handle optional '+' or '-' sign.

### Read Digits
```cpp
while(i < n && isdigit(s[i])) {
    ans = ans * 10 + (s[i] - '0');
    if(ans * sign >= INT_MAX) return INT_MAX;
    if(ans * sign <= INT_MIN) return INT_MIN;
    i++;
}
```
- Read digits one by one
- Build the number
- Check for overflow and clamp

### Return Result
```cpp
return (int)ans * sign;
```

---

## Edge Cases

- **Leading spaces:** `"   42"` → `42`
- **Negative number:** `"   -42"` → `-42`
- **Trailing non-digits:** `"4193 with words"` → `4193`
- **No digits:** `"words and 987"` → `0`
- **Overflow positive:** `"2147483648"` → `2147483647` (INT_MAX)
- **Overflow negative:** `"-91283472332"` → `-2147483648` (INT_MIN)
- **Plus sign:** `"+1"` → `1`
- **Empty string:** `""` → `0`

---

## Time Complexity

- **O(n)** where n = length of string `s`

## Space Complexity

- **O(1)** — only a few variables

---

## References

- 🔗 [LeetCode Problem — String to Integer (atoi)](https://leetcode.com/problems/string-to-integer-atoi/)  
- 🔗 [GeeksforGeeks — Implement atoi()](https://www.geeksforgeeks.org/implement-atoi/)