# Longest Common Prefix

## Problem Link
🔗 [LeetCode 14 — Longest Common Prefix](https://leetcode.com/problems/longest-common-prefix/)

---

## What is this Problem?

Write a function to find the **longest common prefix** string amongst an array of strings.

If there is no common prefix, return an empty string `""`.

**Examples:**
```
Input:  strs = ["flower","flow","flight"]
Output: "fl"

Input:  strs = ["dog","racecar","car"]
Output: ""
Explanation: There is no common prefix among the input strings.

Input:  strs = ["interspecies","interstellar","interstate"]
Output: "inters"
```

---

## The Problem Explained

We need to find the longest string that is a prefix of ALL strings in the array. We compare characters one by one from the start of each string.

**Key idea:** Start with the first string as the prefix. Then compare it with each subsequent string, trimming the prefix until it matches the beginning of the current string.

```
strs = ["flower", "flow", "flight"]

prefix = "flower"

Compare with "flow":
  "flower" vs "flow"
  Common: "flow" → prefix = "flow"

Compare with "flight":
  "flow" vs "flight"
  Common: "fl" → prefix = "fl"

Result: "fl" ✓
```

---

## HOOK TO REMEMBER FOREVER

**"START WITH FIRST STRING AS PREFIX. TRIM IT DOWN UNTIL IT MATCHES EVERY STRING."**

Every time you see "longest common prefix":
- ✅ Initialize prefix with the first string
- ✅ For each subsequent string, compare character by character
- ✅ Trim prefix to the matching portion
- ✅ If prefix becomes empty, return ""
- ✅ O(S) where S = sum of all characters in all strings

---

## How It Works Step By Step

### The Strategy

```
strs = ["flower", "flow", "flight"]

prefix = "flower"

i=1: curr = "flow"
  j=0: 'f'=='f' → j=1
  j=1: 'l'=='l' → j=2
  j=2: 'o'=='o' → j=3
  j=3: 'w'=='w' → j=4
  j=4: 'e' vs 'r' → break
  prefix = "flow" (substr 0..4)

i=2: curr = "flight"
  j=0: 'f'=='f' → j=1
  j=1: 'l'=='l' → j=2
  j=2: 'o' vs 'i' → break
  prefix = "fl" (substr 0..2)

Return "fl" ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        string prefix = strs[0];
        int n = strs.size();
        for(int i = 1; i < n; i++) {
            string curr = strs[i];
            int j = 0;
            while(j < curr.size() && j < prefix.size()) {
                if(curr[j] == prefix[j]) {
                    j++;
                    continue;
                } else {
                    break;
                }
            }
            prefix = prefix.substr(0, j);
        }
        return prefix;
    }
};
```

---

## Code Explanation

### Initialize
```cpp
string prefix = strs[0];
```
Start with the first string as the candidate prefix.

### Compare with Each String
```cpp
for(int i = 1; i < n; i++) {
    string curr = strs[i];
    int j = 0;
    while(j < curr.size() && j < prefix.size()) {
        if(curr[j] == prefix[j]) {
            j++;
        } else {
            break;
        }
    }
    prefix = prefix.substr(0, j);
}
```
- For each string, compare character by character with the current prefix
- Find how many characters match (`j`)
- Trim the prefix to the matching portion

### Return Result
```cpp
return prefix;
```
After processing all strings, return the remaining prefix.

---

## Edge Cases

- **No common prefix:** `["dog","racecar","car"]` → `""`
- **Single string:** `["hello"]` → `"hello"`
- **One string is prefix of another:** `["flow","flower"]` → `"flow"`
- **Empty string in array:** `["","abc"]` → `""`
- **All same strings:** `["abc","abc","abc"]` → `"abc"`

---

## Time Complexity

- **O(S)** where S = sum of all characters in all strings
- In the worst case, we compare every character of every string

## Space Complexity

- **O(1)** extra space (excluding output)

---

## References

- 🔗 [LeetCode Problem — Longest Common Prefix](https://leetcode.com/problems/longest-common-prefix/)