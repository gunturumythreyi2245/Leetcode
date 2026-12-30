class Solution {
public:
    vector<int> remainingMethods(int n, int k, vector<vector<int>>& invocations) {
        vector<vector<int>> adj(n);
        for (const auto& inv : invocations) {
            adj[inv[0]].push_back(inv[1]);
        }
        
        vector<bool> suspicious(n, false);
        queue<int> q;
        q.push(k);
        suspicious[k] = true;
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (!suspicious[v]) {
                    suspicious[v] = true;
                    q.push(v);
                }
            }
        }
        
        vector<int> ans;
        for (int u = 0; u < n; ++u) {
            if (suspicious[u]) continue;
            for (int v : adj[u]) {
                if (suspicious[v]) {
                    ans.resize(n);
                    iota(ans.begin(), ans.end(), 0);
                    return ans;
                }
            }
            ans.push_back(u);
        }
        
        return ans;
    }
};
