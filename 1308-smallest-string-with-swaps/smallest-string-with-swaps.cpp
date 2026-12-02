class Solution {
public:
    vector<int> parent;
    
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        
        for (const auto& p : pairs) {
            int rootA = find(p[0]);
            int rootB = find(p[1]);
            if (rootA != rootB) {
                parent[rootA] = rootB;
            }
        }
        
        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; ++i) {
            groups[find(i)].push_back(i);
        }
        
        for (auto& [root, indices] : groups) {
            string chars = "";
            for (int idx : indices) {
                chars += s[idx];
            }
            sort(chars.begin(), chars.end());
            for (int i = 0; i < indices.size(); ++i) {
                s[indices[i]] = chars[i];
            }
        }
        
        return s;
    }
};
