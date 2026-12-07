# Integer to Roman

## Problem Link
🔗 [LeetCode 12 — Integer to Roman](https://leetcode.com/problems/integer-to-roman/)

---

## What is this Problem?

Given an integer, convert it to a **roman numeral**.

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

Roman numerals are formed by appending the conversions of decimal place values from highest to lowest. Converting a decimal place value into a Roman numeral has the following rules:

- If the value does not start with 4 or 9, select the symbol of the maximal value that can be subtracted from the input, append that symbol to the result, subtract its value, and convert the remainder to a Roman numeral.
- If the value starts with 4 or 9, use the **subtractive form** representing one symbol subtracted from the following symbol (e.g., 4 is 1 (`I`) less than 5 (`V`): `IV`, and 9 is 1 (`I`) less than 10 (`X`): `IX`). Only the following subtractive forms are used: 4 (`IV`), 9 (`IX`), 40 (`XL`), 90 (`XC`), 400 (`CD`), and 900 (`CM`).

**Examples:**
```
Input:  num = 3
Output: "III"

Input:  num = 58
Output: "LVIII"
Explanation: L = 50, V = 5, III = 3.

Input:  num = 1994
Output: "MCMXCIV"
Explanation: M = 1000, CM = 900, XC = 90, IV = 4.
```

---

## The Problem Explained

We convert an integer to Roman numerals by greedily subtracting the largest possible Roman value from the number and appending the corresponding symbol.

```
num = 1994

1994 >= 1000 → "M", num = 994
994 >= 900  → "CM", num = 94
94 >= 90   → "XC", num = 4
4 >= 4     → "IV", num = 0

Result: "MCMXCIV" ✓
```

**Key idea:** Use a lookup table of value-symbol pairs (including subtractive forms), and greedily subtract the largest value that fits.

---

## HOOK TO REMEMBER FOREVER

**"GREEDILY SUBTRACT THE LARGEST VALUE. USE A LOOKUP TABLE WITH SUBTRACTIVE FORMS."**

Every time you see "integer to roman":
- ✅ Create a list of value-symbol pairs sorted descending
- ✅ Include subtractive forms (4, 9, 40, 90, 400, 900)
- ✅ Greedily subtract and append symbols
- ✅ O(1) time (max 15 symbols in Roman numerals up to 3999)
- ✅ O(1) space

---

## How It Works Step By Step

### The Strategy

```
symbols = [
    {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
    {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
    {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
]

num = 58

value=1000: 58 < 1000 → skip
value=900:  58 < 900 → skip
value=500:  58 < 500 → skip
value=400:  58 < 400 → skip
value=100:  58 < 100 → skip
value=90:   58 < 90 → skip
value=50:   58 >= 50 → res += "L", num = 8
value=40:   8 < 40 → skip
value=10:   8 < 10 → skip
value=9:    8 < 9 → skip
value=5:    8 >= 5 → res += "V", num = 3
value=4:    3 < 4 → skip
value=1:    3 >= 1 → res += "I", num = 2
            2 >= 1 → res += "I", num = 1
            1 >= 1 → res += "I", num = 0

Result: "LVIII" ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    string intToRoman(int num) {
        vector<pair<int, string>> symbols = {
            {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
            {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
            {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
        };
        string res = "";

        for(auto &[value, symbol] : symbols) {
            if(num == 0) break;

            while(num >= value) {
                num = num - value;
                res += symbol;
            }
        }
        return res;
    }
};
```

---

## Code Explanation

### Lookup Table
```cpp
vector<pair<int, string>> symbols = {
    {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
    {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
    {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
};
```
Sorted in descending order, includes subtractive forms.

### Greedy Subtraction
```cpp
for(auto &[value, symbol] : symbols) {
    if(num == 0) break;
    while(num >= value) {
        num = num - value;
        res += symbol;
    }
}
```
- For each value-symbol pair, subtract as many times as possible
- Append the symbol each time
- Break when num reaches 0

---

## Edge Cases

- **Minimum:** `1` → `"I"`
- **Maximum:** `3999` → `"MMMCMXCIX"`
- **Subtractive forms:** `4` → `"IV"`, `9` → `"IX"`, `40` → `"XL"`
- **Round numbers:** `1000` → `"M"`, `500` → `"D"`

---

## Time Complexity

- **O(1)** — Roman numerals have at most 15 symbols (for numbers up to 3999)
- The while loop runs at most a fixed number of times

## Space Complexity

- **O(1)** — fixed lookup table and output string

---

## References

- 🔗 [LeetCode Problem — Integer to Roman](https://leetcode.com/problems/integer-to-roman/)