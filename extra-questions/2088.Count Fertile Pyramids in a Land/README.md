# Count Fertile Pyramids in a Land

## Problem Link
🔗 [LeetCode 2088 — Count Fertile Pyramids in a Land](https://leetcode.com/problems/count-fertile-pyramids-in-a-land/)

---

## What is this Problem?

A grid of `0`s (barren) and `1`s (fertile). Count **all pyramids** of height **≥ 2**:

- **Pyramid** — apex at top, widening downward
- **Inverse pyramid** — apex at bottom, widening upward

```
grid = [[0,1,0],
        [1,1,1]]
Output: 1        // one pyramid of height 2

grid = [[1,1,1],
        [1,1,1]]
Output: 2        // two height-2 pyramids (one up, one down)
```

---

## The Core Insight — DP for Triangle Heights

Do it in **two passes**: once for inverse pyramids, then reverse the rows and repeat for normal pyramids.

For each cell, instead of storing `0/1`, store the **largest height** whose apex is at that cell:

```
grid[i][j] = min(grid[i-1][j-1], grid[i-1][j+1]) + 1
```

- Only do this if `grid[i][j]` **and** `grid[i-1][j]` are `1` (apex + the cell above it)
- A height `h` at a cell means `h - 1` pyramids end there (heights `2..h`)

After reversing the rows, the same DP counts the other orientation.

---

## HOOK TO REMEMBER FOREVER

**"HEIGHT = MIN(UP-LEFT, UP-RIGHT) + 1. ADD (HEIGHT - 1). RUN TWICE — REVERSE ROWS FOR THE OTHER SHAPE."**

- ✅ `h - 1` pyramids share the same apex (one for every height `2..h`)
- ✅ Check `grid[i-1][j]` too — the center above must be fertile
- ✅ Reverse **rows** (not columns) → orientation flips
- ✅ O(n·m) time, O(1) extra space (grid mutated in place)

---

## Code Full Solution

```cpp
class Solution {
public:
    int countPyramidsInGrid(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        int result = 0;
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < m - 1; j++) {
                if (grid[i][j] && grid[i-1][j]) {
                    grid[i][j] = min(grid[i-1][j-1], grid[i-1][j+1]) + 1;
                    result += (grid[i][j] - 1);   // h-1 pyramids end here
                }
            }
        }
        return result;
    }

    int countPyramids(vector<vector<int>>& grid) {
        int result = countPyramidsInGrid(grid);
        reverse(grid.begin(), grid.end());
        result += countPyramidsInGrid(grid);
        return result;
    }
};
```

---

## Code Explanation

### The DP Cell

```cpp
if (grid[i][j] && grid[i-1][j]) {
    grid[i][j] = min(grid[i-1][j-1], grid[i-1][j+1]) + 1;
}
```

- `grid[i][j]` — apex candidate
- `grid[i-1][j]` — the cell directly above must be filled
- `min(up-left, up-right)` — how far the two sides can extend
- `+1` — adds this apex layer
- Heights `2..h` → `h-1` valid pyramids

### Why Reverse Rows?

```
Normal pyramid:  apex top     → DP needs heights from BELOW
Inverse pyramid: apex bottom  → DP computes directly

Reversing the row order flips the grid vertically,
so the second pass sees normal pyramids as inverse ones.
```

---

## Trace: `[[0,1,0],[1,1,1]]`

```
Pass 1 (as-is, counts inverse pyramids):
i=1,j=1: grid[1][1]=1, grid[0][1]=1
         grid[1][1] = min(0,0)+1 = 1 → result += 0

Reverse → [[1,1,1],[0,1,0]]

Pass 2:
i=1,j=1: grid[1][1]=1, grid[0][1]=1
         grid[1][1] = min(1,1)+1 = 2 → result += 1

Return 1 ✓
```

---

## Complexity

| | Value |
|---|---|
| Time | O(n·m) — two passes over the grid |
| Space | O(1) — grid modified in place |

---

## References

- 🔗 [LeetCode 2088 — Count Fertile Pyramids in a Land](https://leetcode.com/problems/count-fertile-pyramids-in-a-land/)
- 🔗 Related: [LeetCode 1277 — Count Square Submatrices with All Ones](https://leetcode.com/problems/count-square-submatrices-with-all-ones/)
