# Reverse Words in a String

## Problem Link
🔗 [LeetCode 151 — Reverse Words in a String](https://leetcode.com/problems/reverse-words-in-a-string/)

---

## What is this Problem?

Given an input string `s`, reverse the order of the **words**. A word is defined as a sequence of non-space characters. The words in `s` will be separated by at least one space.

Return a string of the words in reverse order concatenated by a single space.

**Examples:**
```
Input:  s = "the sky is blue"
Output: "blue is sky the"

Input:  s = "  hello world  "
Output: "world hello"
Explanation: Your reversed string should not contain leading or trailing spaces.

Input:  s = "a good   example"
Output: "example good a"
Explanation: You need to reduce multiple spaces between two words to a single space in the reversed string.
```

---

## The Problem Explained

We need to take a string that may have leading, trailing, or multiple spaces between words, and return a string with the words reversed and separated by exactly one space (no leading/trailing spaces).

**Key idea:** Iterate through the string, collect words, and prepend each new word to the result string.

```
"  hello world  "

Step 1: Skip leading spaces → i=2
Step 2: Collect "hello" → temp="hello"
Step 3: Skip space → i=7
Step 4: Collect "world" → temp="world"
Step 5: Combine → "world hello"
```

---

## HOOK TO REMEMBER FOREVER

**"COLLECT WORD, THEN PREPEND TO RESULT."**

Every time you see "reverse words in a string":
- ✅ Use two pointers (i, j) to skip spaces and collect characters
- ✅ Build each word in a temporary string
- ✅ Prepend the word to the answer (or append and reverse at the end)
- ✅ Handle edge cases: leading spaces, trailing spaces, multiple spaces
- ✅ O(n) time, O(n) space

---

## How It Works Step By Step

### The Strategy

```
s = "the sky is blue"

Think of it like collecting words and stacking them:
  Word 1: "the"  → ans = "the"
  Word 2: "sky"  → ans = "sky the"
  Word 3: "is"   → ans = "is sky the"
  Word 4: "blue" → ans = "blue is sky the"

Each new word goes to the FRONT of the answer.
```

### Character-by-Character Walkthrough

```
s = "the sky is blue"
     0123456789012345

i=0, j=0: s[0]='t' → temp="t", j=1
i=0, j=1: s[1]='h' → temp="th", j=2
i=0, j=2: s[2]='e' → temp="the", j=3
i=0, j=3: s[3]=' ' → ans="the", i=3, temp=""
i=3, j=4: s[4]=' ' → i=4, j=5 (skip space)
i=4, j=5: s[5]='s' → temp="s", j=6
... continue collecting "sky"
i=4, j=8: s[8]=' ' → ans="sky the", i=8, temp=""
... continue collecting "is" and "blue"

Final: ans = "blue is sky the" ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    string reverseWords(string s) {
        int i = 0;
        int j = 0;
        int n = s.size();
        string temp = "", ans = "";

        while(j < n) {
            if(s[j] == ' ' && i == j) {
                i++;
                j++;
            } else if(s[j] != ' ') {
                temp = temp + s[j];
                j++;
            } else {
                if(ans == "") ans = temp;
                else ans = temp + " " + ans;
                i = j;
                temp = "";
            }
        }

        if(temp != "") {
            if(ans == "") ans = temp;
            else ans = temp + " " + ans;
        }

        return ans;
    }
};
```

---

## Code Explanation

### Initialize
```cpp
int i = 0, j = 0;
string temp = "", ans = "";
```
- **`i`**: Points to the start of current word
- **`j`**: Scans through the string
- **`temp`**: Collects characters of the current word
- **`ans`**: Builds the reversed result

### Skip Leading/Extra Spaces
```cpp
if(s[j] == ' ' && i == j) {
    i++;
    j++;
}
```
When both pointers are at a space, skip it (handles leading and multiple spaces).

### Collect Characters
```cpp
else if(s[j] != ' ') {
    temp = temp + s[j];
    j++;
}
```
Non-space characters are added to the current word.

### Word Complete (Space Found)
```cpp
else {
    if(ans == "") ans = temp;
    else ans = temp + " " + ans;
    i = j;
    temp = "";
}
```
When a space is found after a word, prepend the word to `ans`.

### Last Word Handling
```cpp
if(temp != "") {
    if(ans == "") ans = temp;
    else ans = temp + " " + ans;
}
```
Handle the case where the string doesn't end with a space.

---

## Edge Cases

- **Leading spaces:** `"  hello"` → `"hello"`
- **Trailing spaces:** `"hello  "` → `"hello"`
- **Multiple spaces between words:** `"a  b"` → `"b a"`
- **Single word:** `"hello"` → `"hello"`
- **Empty string:** `""` → `""`

---

## Time Complexity

- **O(n)** where n = length of string `s`
- Single pass through the string

## Space Complexity

- **O(n)** for the result string and temporary word storage

---

## References

- 🔗 [LeetCode Problem — Reverse Words in a String](https://leetcode.com/problems/reverse-words-in-a-string/)