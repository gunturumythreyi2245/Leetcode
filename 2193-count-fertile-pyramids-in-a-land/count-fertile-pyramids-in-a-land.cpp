class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int ans = 0;

        auto count = [&](vector<vector<int>> g) {
            int res = 0;
            for (int i = m - 2; i >= 0; --i) {
                for (int j = 1; j < n - 1; ++j) {
                    if (g[i][j] == 1 && g[i + 1][j] > 0) {
                        g[i][j] = 1 + min({g[i + 1][j - 1], g[i + 1][j], g[i + 1][j + 1]});
                        res += g[i][j] - 1;
                    }
                }
            }
            return res;
        };

        ans += count(grid);
        reverse(grid.begin(), grid.end());
        ans += count(grid);

        return ans;
    }
};