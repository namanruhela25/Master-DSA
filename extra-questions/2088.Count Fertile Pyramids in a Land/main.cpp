class Solution {
public:
    int countPyraidsInGrid(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        int result = 0;
        for(int i=1;i<n;i++) {
            for(int j=1;j<m-1;j++) {
                if(grid[i][j] && grid[i-1][j]) {
                    grid[i][j] = min(grid[i-1][j-1],grid[i-1][j+1]) + 1;
                    result+=(grid[i][j] - 1); // h - 1 , pyramids are possible from this apex
                }
            }
        }
        return result;
    }

    int countPyramids(vector<vector<int>>& grid) {
        int result = 0;
        result = countPyraidsInGrid(grid);
        reverse(grid.begin(),grid.end());
        result += countPyraidsInGrid(grid);
        return result;
    }
};