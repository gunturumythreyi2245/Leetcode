class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        const int maxMask = 1 << n;
        vector<int> need(n, 0);
        vector<int> dp(maxMask, -1);
        dp[0] = 0;

        for (const auto& edge : edges) {
            need[edge[1]] |= (1 << edge[0]);
        }
        for (unsigned int mask = 0; mask < maxMask; ++mask) {
            if (dp[mask] == -1) continue;
            int pos = __builtin_popcount(mask) + 1;
            for (int i = 0; i < n; ++i) {
                if ((mask >> i) & 1) continue;
                if ((mask & need[i]) == need[i]) {
                    int newMask = mask | (1 << i);
                    dp[newMask] = max(dp[newMask], dp[mask] + pos * score[i]);
                }
            }
        }
        return dp[maxMask - 1];
    }
};
