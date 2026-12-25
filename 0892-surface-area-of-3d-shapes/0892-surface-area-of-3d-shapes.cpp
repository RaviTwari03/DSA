class Solution {
public:
    int surfaceArea(vector<vector<int>>& grid) {
        int n = static_cast<int>(grid.size());
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};
        int area = 0;

        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                int h = grid[r][c];
                if (h == 0) continue;

                area += 4 * h + 2;
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];
                    if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                        area -= min(h, grid[nr][nc]);
                    }
                }
            }
        }

        return area;
    }
};