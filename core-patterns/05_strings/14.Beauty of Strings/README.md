# Sum of Beauty of All Substrings

## Problem Link
🔗 [LeetCode 1781 — Sum of Beauty of All Substrings](https://leetcode.com/problems/sum-of-beauty-of-all-substrings/)

---

## What is this Problem?

The **beauty** of a string is the difference in frequencies between the most frequent and least frequent characters.

- For example, the beauty of `"abaacc"` is `3 - 1 = 2`.

Given a string `s`, return the sum of **beauty** of all of its substrings.

**Examples:**
```
Input:  s = "aabcb"
Output: 5
Explanation: The substrings with non-zero beauty are:
["aab","aabc","aabcb","abcb","bcb"], each with beauty = 1.

Input:  s = "aabcbaa"
Output: 17
```

---

## The Problem Explained

For every substring of `s`, we calculate its beauty (max frequency - min frequency among characters present), and sum all these beauties.

```
s = "aabcb"

Substrings and their beauties:
"a"     → max=1, min=1 → beauty=0
"aa"    → max=2, min=2 → beauty=0
"aab"   → max=2, min=1 → beauty=1
"aabc"  → max=2, min=1 → beauty=1
"aabcb" → max=2, min=1 → beauty=1
"ab"    → max=1, min=1 → beauty=0
"abc"   → max=1, min=1 → beauty=0
"abcb"  → max=2, min=1 → beauty=1
"bc"    → max=1, min=1 → beauty=0
"bcb"   → max=2, min=1 → beauty=1
"cb"    → max=1, min=1 → beauty=0

Non-zero beauties: 1+1+1+1+1 = 5 ✓
```

**Key idea:** For each starting position, expand the substring and maintain a frequency array. Calculate beauty for each substring.

---

## HOOK TO REMEMBER FOREVER

**"FOR EACH START, EXPAND RIGHT. TRACK FREQUENCIES. BEAUTY = MAX - MIN FREQUENCY."**

Every time you see "sum of beauty of substrings":
- ✅ Use nested loops: outer for start, inner for end
- ✅ Maintain a frequency array of size 26
- ✅ For each substring, compute max and min non-zero frequencies
- ✅ Add (max - min) to the sum
- ✅ O(n² × 26) time, O(1) space

---

## How It Works Step By Step

### The Strategy

```
s = "aabcb"

i=0 (start at 'a'):
  j=0: "a"     → freq[a]=1 → max=1, min=1 → beauty=0, sum=0
  j=1: "aa"    → freq[a]=2 → max=2, min=2 → beauty=0, sum=0
  j=2: "aab"   → freq[a]=2, freq[b]=1 → max=2, min=1 → beauty=1, sum=1
  j=3: "aabc"  → freq[a]=2, freq[b]=1, freq[c]=1 → max=2, min=1 → beauty=1, sum=2
  j=4: "aabcb" → freq[a]=2, freq[b]=2, freq[c]=1 → max=2, min=1 → beauty=1, sum=3

i=1 (start at 'a'):
  j=1: "a"     → beauty=0, sum=3
  j=2: "ab"    → beauty=0, sum=3
  j=3: "abc"   → beauty=0, sum=3
  j=4: "abcb"  → freq[a]=1, freq[b]=2, freq[c]=1 → max=2, min=1 → beauty=1, sum=4

i=2 (start at 'b'):
  j=2: "b"     → beauty=0, sum=4
  j=3: "bc"    → beauty=0, sum=4
  j=4: "bcb"   → freq[b]=2, freq[c]=1 → max=2, min=1 → beauty=1, sum=5

i=3 (start at 'c'):
  j=3: "c"     → beauty=0, sum=5
  j=4: "cb"    → beauty=0, sum=5

i=4 (start at 'b'):
  j=4: "b"     → beauty=0, sum=5

Return 5 ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    int countMax(vector<int> &freq) {
        int max_val = INT_MIN;
        for(int i = 0; i < freq.size(); i++) {
            if(freq[i] != 0)
                max_val = max(max_val, freq[i]);
        }
        return max_val;
    }

    int countMin(vector<int> &freq) {
        int min_val = INT_MAX;
        for(int i = 0; i < freq.size(); i++) {
            if(freq[i] != 0)
                min_val = min(min_val, freq[i]);
        }
        return min_val;
    }

    int beautySum(string s) {
        int n = s.size();
        int sum = 0;

        for(int i = 0; i < n; i++) {
            vector<int> freq(26, 0);
            for(int j = i; j < n; j++) {
                freq[s[j] - 'a']++;
                int result = countMax(freq) - countMin(freq);
                sum = sum + result;
            }
        }
        return sum;
    }
};
```

---

## Code Explanation

### countMax Function
```cpp
int countMax(vector<int> &freq) {
    int max_val = INT_MIN;
    for(int i = 0; i < freq.size(); i++) {
        if(freq[i] != 0)
            max_val = max(max_val, freq[i]);
    }
    return max_val;
}
```
Finds the maximum non-zero frequency in the array.

### countMin Function
```cpp
int countMin(vector<int> &freq) {
    int min_val = INT_MAX;
    for(int i = 0; i < freq.size(); i++) {
        if(freq[i] != 0)
            min_val = min(min_val, freq[i]);
    }
    return min_val;
}
```
Finds the minimum non-zero frequency in the array.

### Main Logic
```cpp
for(int i = 0; i < n; i++) {
    vector<int> freq(26, 0);
    for(int j = i; j < n; j++) {
        freq[s[j] - 'a']++;
        int result = countMax(freq) - countMin(freq);
        sum = sum + result;
    }
}
```
- For each starting position `i`, reset frequency array
- Expand substring by incrementing `j`
- Update frequency, compute beauty, add to sum

---

## Edge Cases

- **Single character:** `"a"` → beauty=0, sum=0
- **All same:** `"aaa"` → all substrings have beauty=0, sum=0
- **Two different chars:** `"ab"` → beauty=0 (both freq=1), sum=0
- **Repeated:** `"aab"` → "aab" has beauty=1

---

## Time Complexity

- **O(n² × 26)** where n = length of string
- Outer loop: O(n)
- Inner loop: O(n)
- countMax/countMin: O(26) each

## Space Complexity

- **O(1)** — fixed frequency array of 26 elements

---

## References

- 🔗 [LeetCode Problem — Sum of Beauty of All Substrings](https://leetcode.com/problems/sum-of-beauty-of-all-substrings/)  
- 🔗 [GeeksforGeeks — Beauty of a String](https://www.geeksforgeeks.org/beauty-of-a-string/)