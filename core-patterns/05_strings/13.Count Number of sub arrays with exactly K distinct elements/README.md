# Subarrays with K Different Integers

## Problem Link
🔗 [LeetCode 992 — Subarrays with K Different Integers](https://leetcode.com/problems/subarrays-with-k-different-integers/)

---

## What is this Problem?

Given an integer array `nums` and an integer `k`, return the number of **good subarrays** of `nums`.

A good array is an array where the number of different integers in that array is **exactly** `k`.

**Examples:**
```
Input:  nums = [1,2,1,2,3], k = 2
Output: 7
Explanation: Subarrays formed with exactly 2 different integers:
[1,2], [2,1], [1,2], [2,3], [1,2,1], [2,1,2], [1,2,1,2]

Input:  nums = [1,2,1,3,4], k = 3
Output: 3
Explanation: Subarrays formed with exactly 3 different integers:
[1,2,1,3], [2,1,3], [1,3,4]
```

---

## The Problem Explained

We need to count subarrays (contiguous) that contain exactly `k` distinct integers.

**Key idea:** The number of subarrays with exactly `k` distinct = (subarrays with at most `k` distinct) - (subarrays with at most `k-1` distinct).

Alternatively, use a sliding window with two pointers to count subarrays with exactly `k` distinct integers directly.

```
nums = [1,2,1,2,3], k = 2

Subarrays with exactly 2 distinct:
[1,2] at index 0-1
[2,1] at index 1-2
[1,2] at index 2-3
[2,3] at index 3-4
[1,2,1] at index 0-2
[2,1,2] at index 1-3
[1,2,1,2] at index 0-3

Total: 7 ✓
```

---

## HOOK TO REMEMBER FOREVER

**"EXACTLY K = AT MOST K MINUS AT MOST K-1."**

Every time you see "subarrays with exactly K distinct":
- ✅ Use sliding window with two pointers
- ✅ Count subarrays with at most K distinct
- ✅ Subtract count of at most K-1 distinct
- ✅ Or use direct approach with i_valid pointer
- ✅ O(n) time, O(n) space

---

## How It Works Step By Step

### The Strategy (Direct Approach)

The code uses a direct approach with two pointers:
- `i` and `i_valid` track the left boundary
- `j` is the right boundary
- When distinct count > k, shrink from left
- When distinct count == k, count valid subarrays

```
nums = [1,2,1,2,3], k = 2

j=0: nums[0]=1 → mp={1:1}, size=1
  size < k → no count
  result += 0

j=1: nums[1]=2 → mp={1:1, 2:1}, size=2
  size == k → result += 1 + (i - i_valid) = 1 + (0-0) = 1
  result = 1

j=2: nums[2]=1 → mp={1:2, 2:1}, size=2
  Shrink: mp[1]>1 → mp[1]--, i++ → mp={1:1, 2:1}, i=1
  size == k → result += 1 + (1-0) = 2
  result = 3

j=3: nums[3]=2 → mp={1:1, 2:2}, size=2
  Shrink: mp[2]>1 → mp[2]--, i++ → mp={1:1, 2:1}, i=2
  size == k → result += 1 + (2-0) = 3
  result = 6

j=4: nums[4]=3 → mp={1:1, 2:1, 3:1}, size=3 > k
  Shrink: remove nums[0]=1 → mp={2:1, 3:1}, i=1, i_valid=1
  size=2 == k → result += 1 + (1-1) = 1
  result = 7

Return 7 ✓
```

---

## Code Full Solution

```cpp
class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        int n = nums.size();
        int i = 0, j = 0;
        int i_valid = 0;
        
        int result = 0;
        unordered_map<int, int> mp;

        while(j < n) {
            mp[nums[j]]++;
            
            // Handle greater case
            while(mp.size() > k) {
                mp[nums[i]]--;
                if(mp[nums[i]] == 0) {
                    mp.erase(nums[i]);
                }
                i++;
                i_valid = i;
            }

            // Handle: take only smallest valid subarray
            while(mp[nums[i]] > 1) {
                mp[nums[i]]--;
                i++;
            }
            
            if(mp.size() == k)
                result = result + (1 + (i - i_valid));
            j++;
        }
        return result;
    }
};
```

---

## Code Explanation

### Initialize
```cpp
int i = 0, j = 0;
int i_valid = 0;
unordered_map<int, int> mp;
```
- `i`: left pointer for shrinking
- `j`: right pointer
- `i_valid`: marks the start of the valid window
- `mp`: frequency map

### Expand Window
```cpp
mp[nums[j]]++;
```
Add current element to the window.

### Shrink if Too Many Distinct
```cpp
while(mp.size() > k) {
    mp[nums[i]]--;
    if(mp[nums[i]] == 0) {
        mp.erase(nums[i]);
    }
    i++;
    i_valid = i;
}
```
If distinct count exceeds k, shrink from left until it's ≤ k.

### Shrink to Minimal Valid Window
```cpp
while(mp[nums[i]] > 1) {
    mp[nums[i]]--;
    i++;
}
```
Shrink while the leftmost element has frequency > 1 (to find the minimal valid window).

### Count Subarrays
```cpp
if(mp.size() == k)
    result = result + (1 + (i - i_valid));
```
Number of valid subarrays ending at j = 1 + (i - i_valid).

---

## Edge Cases

- **k = 1:** Count subarrays with all same elements
- **k = n:** Entire array must have n distinct elements
- **Single element:** `[1]`, k=1 → 1
- **All same:** `[1,1,1]`, k=1 → 6 (all subarrays)

---

## Time Complexity

- **O(n)** where n = length of array
- Each element is added and removed at most once

## Space Complexity

- **O(n)** for the hash map

---

## References

- 🔗 [LeetCode Problem — Subarrays with K Different Integers](https://leetcode.com/problems/subarrays-with-k-different-integers/)  
- 🔗 [GeeksforGeeks — Subarrays with K Different Integers](https://www.geeksforgeeks.org/subarrays-with-k-different-integers/)