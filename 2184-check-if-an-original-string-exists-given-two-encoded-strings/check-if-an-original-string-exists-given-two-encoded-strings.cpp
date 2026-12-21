class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size();
        int m = s2.size();
        vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(m + 1, vector<int>(2000, -1)));
        
        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m) {
                return diff == 0;
            }
            if (dp[i][j][diff + 1000] != -1) {
                return dp[i][j][diff + 1000];
            }
            
            if (i < n && isdigit(s1[i])) {
                int val = 0;
                for (int k = i; k < n && isdigit(s1[k]); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, diff + val)) {
                        return dp[i][j][diff + 1000] = 1;
                    }
                }
            } else if (j < m && isdigit(s2[j])) {
                int val = 0;
                for (int k = j; k < m && isdigit(s2[k]); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - val)) {
                        return dp[i][j][diff + 1000] = 1;
                    }
                }
            } else if (diff > 0) {
                if (j < m && self(self, i, j + 1, diff - 1)) {
                    return dp[i][j][diff + 1000] = 1;
                }
            } else if (diff < 0) {
                if (i < n && self(self, i + 1, j, diff + 1)) {
                    return dp[i][j][diff + 1000] = 1;
                }
            } else {
                if (i < n && j < m && s1[i] == s2[j] && self(self, i + 1, j + 1, 0)) {
                    return dp[i][j][diff + 1000] = 1;
                }
            }
            
            return dp[i][j][diff + 1000] = 0;
        };
        
        return dfs(dfs, 0, 0, 0);
    }
};
