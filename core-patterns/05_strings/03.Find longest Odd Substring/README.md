# Largest Odd Number in String

## Problem Link
🔗 [LeetCode 1903 — Largest Odd Number in String](https://leetcode.com/problems/largest-odd-number-in-string/)

---

## What is this Problem?

You are given a string `num`, representing a large integer. Return the **largest-valued odd integer** (as a string) that is a non-empty substring of `num`, or an empty string `""` if no odd integer exists.

A **substring** is a contiguous sequence of characters within a string.

**Examples:**
```
Input:  num = "52"
Output: "5"
Explanation: The only non-empty substrings are "5", "2", and "52". 
"5" is the only odd number.

Input:  num = "4206"
Output: ""
Explanation: There are no odd digits in "4206", so there is no odd number.

Input:  num = "35427"
Output: "35427"
Explanation: "35427" is already odd.
```

---

## The Problem Explained

An odd number must end with an odd digit (1, 3, 5, 7, or 9). To get the **largest** odd substring, we want the longest possible substring ending at the last odd digit from the right.

**Key idea:** Starting from the rightmost character, find the first odd digit. Everything from the start of the string up to and including that digit forms the largest odd substring.

```
num = "35427"
      01234

Rightmost odd digit is at index 4 ('7').
Largest odd substring = num[0..4] = "35427" ✓
```

---

## HOOK TO REMEMBER FOREVER

**"AN ODD NUMBER ENDS WITH AN ODD DIGIT. FIND THE LAST ODD DIGIT FROM THE RIGHT."**

Every time you see "largest odd substring":
- ✅ Scan from the right for the first odd digit
- ✅ The substring from index 0 to that position is the answer
- ✅ If no odd digit exists, return empty string
- ✅ O(n) time, O(1) space

---

## How It Works Step By Step

### The Strategy

```
num = "35427"

i starts from the last index (4):
  i=4: '7' → 7 % 2 = 1 (odd!) → return num.substr(0, 5) = "35427" ✓
```

### Walkthrough for "4206"

```
num = "4206"
      0123

i=3: '6' → even, continue
i=2: '0' → even, continue
i=1: '2' → even, continue
i=0: '4' → even, continue
Loop ends → return "" ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    string largestOddNumber(string num) {
        int i = num.size() - 1;
        while(i >= 0) {
            if((num[i] - '0') % 2 == 1) {
                return num.substr(0, i + 1);
            }
            i--;
        }
        return "";
    }
};
```

---

## Code Explanation

### Initialize
```cpp
int i = num.size() - 1;
```
Start from the rightmost character.

### Scan from Right
```cpp
while(i >= 0) {
    if((num[i] - '0') % 2 == 1) {
        return num.substr(0, i + 1);
    }
    i--;
}
```
- Check if the digit is odd (`% 2 == 1`)
- If odd, return the substring from index 0 to i (inclusive)
- Otherwise, move left

### No Odd Digit Found
```cpp
return "";
```
If the loop completes without finding an odd digit, return empty string.

---

## Edge Cases

- **All even digits:** `"4206"` → `""`
- **Single odd digit:** `"5"` → `"5"`
- **Single even digit:** `"2"` → `""`
- **Already odd:** `"35427"` → `"35427"`
- **Leading zeros not possible** (input is a valid number string)

---

## Time Complexity

- **O(n)** where n = length of string `num`
- Single pass from right to left

## Space Complexity

- **O(1)** extra space (excluding output substring)

---

## References

- 🔗 [LeetCode Problem — Largest Odd Number in String](https://leetcode.com/problems/largest-odd-number-in-string/)