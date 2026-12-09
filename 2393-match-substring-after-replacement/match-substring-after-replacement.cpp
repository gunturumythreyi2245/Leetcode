class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool valid[128][128] = {};
        for (const auto& m : mappings) {
            valid[m[0]][m[1]] = true;
        }
        
        int n = s.size();
        int m = sub.size();
        
        for (int i = 0; i <= n - m; ++i) {
            bool match = true;
            for (int j = 0; j < m; ++j) {
                if (s[i + j] != sub[j] && !valid[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
        
        return false;
    }
};
