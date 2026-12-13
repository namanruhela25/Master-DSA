# 1844. Replace All Digits with Characters

[LeetCode Problem](https://leetcode.com/problems/replace-all-digits-with-characters/)

## Approach

The string `s` alternates letters at even indices and digits at odd indices. Replace each digit `s[i]` with the character `s[i-1]` shifted forward by `s[i] - '0'` positions. Iterate over odd indices only, update `s[i]` in-place, and return the modified string.

Complexity: **O(n) time**, **O(1) extra space**.

### Shift function conversions

- `x - '0'`: digit char → int (e.g., `'3'` → `3`)
- `(int)ch`: char → ASCII number (e.g., `'a'` → `97`)
- Add them, then `char(asci)`: number → char (e.g., `100` → `'d'`)

So `shift('a', '3')` = `'d'` (`'a'` shifted forward by 3 positions).
