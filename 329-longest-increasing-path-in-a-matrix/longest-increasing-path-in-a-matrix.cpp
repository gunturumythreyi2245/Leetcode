class Solution {
public:
    int longestIncreasingPath(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();
        vector<vector<int>> memo(m, vector<int>(n, 0));
        int ans = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                ans = max(ans, dfs(matrix, memo, i, j));
            }
        }
        return ans;
    }

private:
    int dfs(vector<vector<int>>& matrix, vector<vector<int>>& memo, int r, int c) {
        if (memo[r][c] != 0) {
            return memo[r][c];
        }
        static const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        int m = matrix.size();
        int n = matrix[0].size();
        int best = 1;
        for (auto& d : dirs) {
            int nr = r + d[0];
            int nc = c + d[1];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && matrix[nr][nc] > matrix[r][c]) {
                best = max(best, 1 + dfs(matrix, memo, nr, nc));
            }
        }
        memo[r][c] = best;
        return best;
    }
};
