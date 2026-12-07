# Sort Characters By Frequency

## Problem Link
🔗 [LeetCode 451 — Sort Characters By Frequency](https://leetcode.com/problems/sort-characters-by-frequency/)

---

## What is this Problem?

Given a string `s`, sort it in **decreasing order** based on the **frequency** of the characters. The frequency of a character is the number of times it appears in the string.

Return the sorted string. If there are multiple answers, return any of them.

**Examples:**
```
Input:  s = "tree"
Output: "eert" or "eetr"
Explanation: 'e' appears twice while 'r' and 't' both appear once.
So 'e' must appear before both 'r' and 't'.

Input:  s = "cccaaa"
Output: "aaaccc" or "cccaaa"
Explanation: Both 'c' and 'a' appear three times, so either "cccaaa" or "aaaccc" is acceptable.

Input:  s = "Aabb"
Output: "bbAa" or "bbaA"
Explanation: 'b' appears twice, 'A' and 'a' appear once each, but 'A' and 'a' are different characters.
```

---

## The Problem Explained

We need to sort characters by how often they appear, with the most frequent first. Characters with the same frequency can appear in any order.

**Key idea:** Count frequencies using a map, then sort by frequency in descending order, and build the result string.

```
s = "tree"

Frequency count:
  't': 1
  'r': 1
  'e': 2

Sort by frequency (descending):
  'e': 2 → "ee"
  't': 1 → "t"
  'r': 1 → "r"

Result: "eetr" (or "eert") ✓
```

---

## HOOK TO REMEMBER FOREVER

**"COUNT FREQUENCIES, THEN SORT BY FREQUENCY DESCENDING."**

Every time you see "sort by frequency":
- ✅ Use a map to count character frequencies
- ✅ Sort characters by frequency (descending)
- ✅ Build result string by repeating each character its frequency times
- ✅ O(n log n) time, O(n) space

---

## How It Works Step By Step

### The Strategy

```
s = "tree"

Step 1: Count frequencies
  mp = {'t':1, 'r':1, 'e':2}

Step 2: Sort by frequency (descending)
  myMp = {2:'e', 1:'t', 1:'r'}  (using multimap with greater<int>)

Step 3: Build result
  'e' × 2 = "ee"
  't' × 1 = "t"
  'r' × 1 = "r"
  Result: "eetr" ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    string frequencySort(string s) {
        map<char, int> mp;
        string ans = "";
        for(auto &el : s) {
            mp[el]++;
        }
        multimap<int, char, greater<int>> myMp;
        for(auto &el : mp) {
            myMp.insert({el.second, el.first});
        }

        for(auto &el : myMp) {
            ans += string(el.first, el.second);
        }

        return ans;
    }
};
```

---

## Code Explanation

### Count Frequencies
```cpp
map<char, int> mp;
for(auto &el : s) {
    mp[el]++;
}
```
Count how many times each character appears.

### Sort by Frequency (Descending)
```cpp
multimap<int, char, greater<int>> myMp;
for(auto &el : mp) {
    myMp.insert({el.second, el.first});
}
```
- Use a `multimap` with `greater<int>` comparator for descending order
- Key = frequency, Value = character

### Build Result
```cpp
for(auto &el : myMp) {
    ans += string(el.first, el.second);
}
```
- `string(count, char)` creates a string of `count` copies of `char`
- Append to result in frequency order

---

## Edge Cases

- **Single character:** `"a"` → `"a"`
- **All same:** `"aaaa"` → `"aaaa"`
- **All different:** `"abc"` → any order (all freq 1)
- **Mixed case:** `"Aabb"` → `"bbAa"` or `"bbaA"`

---

## Time Complexity

- **O(n log n)** where n = length of string
- Counting: O(n)
- Sorting: O(k log k) where k = unique characters
- Building result: O(n)

## Space Complexity

- **O(n)** for the maps and result string

---

## References

- 🔗 [LeetCode Problem — Sort Characters By Frequency](https://leetcode.com/problems/sort-characters-by-frequency/)  
- 🔗 [GeeksforGeeks — Sort Characters By Frequency](https://www.geeksforgeeks.org/sort-characters-by-frequency/)