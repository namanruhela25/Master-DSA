# Roman to Integer

## Problem Link
🔗 [LeetCode 13 — Roman to Integer](https://leetcode.com/problems/roman-to-integer/)

---

## What is this Problem?

Given a roman numeral, convert it to an integer.

Roman numerals are represented by seven different symbols: `I, V, X, L, C, D, M`.

| Symbol | Value |
|--------|-------|
| I      | 1     |
| V      | 5     |
| X      | 10    |
| L      | 50    |
| C      | 100   |
| D      | 500   |
| M      | 1000  |

Roman numerals are usually written largest to smallest from left to right. However, the numeral for four is not `IIII`. Instead, the number four is written as `IV` (5 - 1 = 4). Similarly, nine is written as `IX`. There are six instances where subtraction is used:

- `I` can be placed before `V` (5) and `X` (10) to make 4 and 9.
- `X` can be placed before `L` (50) and `C` (100) to make 40 and 90.
- `C` can be placed before `D` (500) and `M` (1000) to make 400 and 900.

**Examples:**
```
Input:  s = "III"
Output: 3

Input:  s = "LVIII"
Output: 58
Explanation: L = 50, V = 5, III = 3.

Input:  s = "MCMXCIV"
Output: 1994
Explanation: M = 1000, CM = 900, XC = 90, IV = 4.
```

---

## The Problem Explained

When a smaller value appears before a larger value, it means **subtraction**. Otherwise, it means **addition**.

```
s = "MCMXCIV"

M  → 1000
CM → 900  (C before M: 1000 - 100)
XC → 90   (X before C: 100 - 10)
IV → 4    (I before V: 5 - 1)

Total: 1000 + 900 + 90 + 4 = 1994 ✓
```

**Key idea:** For each character, compare its value with the next character's value. If current < next, subtract; otherwise, add.

---

## HOOK TO REMEMBER FOREVER

**"IF CURRENT < NEXT, SUBTRACT. ELSE, ADD."**

Every time you see "roman to integer":
- ✅ Map each Roman symbol to its value
- ✅ Compare current value with next value
- ✅ If current < next → subtract current
- ✅ If current >= next → add current
- ✅ O(n) time, O(1) space

---

## How It Works Step By Step

### The Strategy

```
s = "MCMXCIV"

i=0: 'M'=1000, next='C'=100 → 1000 >= 100 → add 1000, num=1000
i=1: 'C'=100, next='M'=1000 → 100 < 1000 → subtract, num=1000-100=900, i++
i=3: 'X'=10, next='C'=100 → 10 < 100 → subtract, num=900-10=890, i++
i=5: 'I'=1, next='V'=5 → 1 < 5 → subtract, num=890-1=889, i++
Wait, let me recalculate...

Actually the code adds (second - first) when first < second:
i=0: M=1000, C=100 → 1000 >= 100 → num += 1000 = 1000
i=1: C=100, M=1000 → 100 < 1000 → num += (1000-100) = 900, i++ → num=1900
i=3: X=10, C=100 → 10 < 100 → num += (100-10) = 90, i++ → num=1990
i=5: I=1, V=5 → 1 < 5 → num += (5-1) = 4, i++ → num=1994

Return 1994 ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    int convert(char ch) {
        switch(ch) {
            case 'I': return 1;
            case 'V': return 5;
            case 'X': return 10;
            case 'L': return 50;
            case 'C': return 100;
            case 'D': return 500;
            case 'M': return 1000;
            default: return 0;
        }
    }

    int romanToInt(String s) {
        int num = 0;
        for(int i = 0; i < s.length(); i++) {
            int first = convert(s.charAt(i));
            int second = (i < s.length() - 1) ? convert(s.charAt(i + 1)) : 0;

            if(first < second) {
                num = num + (second - first);
                i++;
            } else {
                num = num + first;
            }
        }
        return num;
    }
};
```

---

## Code Explanation

### Convert Function
```cpp
int convert(char ch) {
    switch(ch) {
        case 'I': return 1;
        // ... other cases
    }
}
```
Maps each Roman symbol to its integer value.

### Main Logic
```cpp
int first = convert(s.charAt(i));
int second = (i < s.length() - 1) ? convert(s.charAt(i + 1)) : 0;
```
Get current value and next value (0 if at end).

### Subtraction vs Addition
```cpp
if(first < second) {
    num = num + (second - first);
    i++;  // Skip next character
} else {
    num = num + first;
}
```
- If current < next: subtract (add the difference, skip next)
- Otherwise: just add current

---

## Edge Cases

- **Single character:** `"I"` → `1`
- **All additions:** `"III"` → `3`
- **Subtraction cases:** `"IV"` → `4`, `"IX"` → `9`
- **Complex:** `"MCMXCIV"` → `1994`
- **Largest value:** `"MMMCMXCIX"` → `3999`

---

## Time Complexity

- **O(n)** where n = length of string `s`

## Space Complexity

- **O(1)** — only a few integer variables

---

## References

- 🔗 [LeetCode Problem — Roman to Integer](https://leetcode.com/problems/roman-to-integer/)