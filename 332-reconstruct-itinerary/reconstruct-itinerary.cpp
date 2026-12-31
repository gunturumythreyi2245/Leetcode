class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        unordered_map<string, priority_queue<string, vector<string>, greater<string>>> graph;
        for (const auto& t : tickets) {
            graph[t[0]].push(t[1]);
        }

        vector<string> itinerary;
        auto dfs = [&](auto& self, const string& airport) -> void {
            auto& pq = graph[airport];
            while (!pq.empty()) {
                string next = pq.top();
                pq.pop();
                self(self, next);
            }
            itinerary.push_back(airport);
        };

        dfs(dfs, "JFK");
        reverse(itinerary.begin(), itinerary.end());
        return itinerary;
    }
};
