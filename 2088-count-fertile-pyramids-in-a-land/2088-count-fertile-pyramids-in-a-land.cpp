class Solution {
    int countDirected(const vector<vector<int>>& grid, bool downward) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        vector<vector<int>> dp(m, vector<int>(n, 0));
        int total = 0;

        int startRow = downward ? m - 1 : 0;
        int endRow = downward ? -1 : m;
        int step = downward ? -1 : 1;

        for (int r = startRow; r != endRow; r += step) {
            int nextRow = r + (downward ? 1 : -1);
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    dp[r][c] = 0;
                    continue;
                }
                if (nextRow < 0 || nextRow >= m) {
                    dp[r][c] = 1;
                } else {
                    int left = (c > 0) ? dp[nextRow][c - 1] : 0;
                    int mid = dp[nextRow][c];
                    int right = (c + 1 < n) ? dp[nextRow][c + 1] : 0;
                    dp[r][c] = 1 + min({left, mid, right});
                }
                if (dp[r][c] > 1) {
                    total += dp[r][c] - 1;
                }
            }
        }

        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        return countDirected(grid, true) + countDirected(grid, false);
    }
};