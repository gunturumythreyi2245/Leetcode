#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

using namespace std;

class Solution {
public:
    vector<int> maxActiveSectionsAfterTrade(string s, vector<vector<int>>& queries) {
        int n = s.size();
        int baseOnes = count(s.begin(), s.end(), '1');
        
        vector<pair<int, int>> runs;
        for (int idx = 0; idx < n; ) {
            if (s[idx] == '0') {
                int start = idx;
                while (idx < n && s[idx] == '0') idx++;
                runs.push_back({start, idx - 1});
            } else {
                idx++;
            }
        }
        
        int k = runs.size();
        if (k < 2) return vector<int>(queries.size(), baseOnes);
        
        int m = k - 1;
        int maxLog = 32 - __builtin_clz(m);
        vector<vector<int>> table(maxLog, vector<int>(m));
        for (int i = 0; i < m; i++) {
            int lenA = runs[i].second - runs[i].first + 1;
            int lenB = runs[i + 1].second - runs[i + 1].first + 1;
            table[0][i] = lenA + lenB;
        }
        
        for (int p = 1; p < maxLog; p++) {
            for (int i = 0; i + (1 << p) <= m; i++) {
                table[p][i] = max(table[p - 1][i], table[p - 1][i + (1 << (p - 1))]);
            }
        }
        
        auto getMax = [&](int leftIdx, int rightIdx) {
            if (leftIdx > rightIdx) return 0;
            int p = 31 - __builtin_clz(rightIdx - leftIdx + 1);
            return max(table[p][leftIdx], table[p][rightIdx - (1 << p) + 1]);
        };
        
        vector<int> output;
        output.reserve(queries.size());
        
        for (const auto& q : queries) {
            int l = q[0], r = q[1];
            
            int first = lower_bound(runs.begin(), runs.end(), l, [](const pair<int, int>& a, int val) {
                return a.second < val;
            }) - runs.begin();
            
            int last = upper_bound(runs.begin(), runs.end(), r, [](int val, const pair<int, int>& a) {
                return val < a.first;
            }) - runs.begin() - 1;
            
            if (first >= last) {
                output.push_back(baseOnes);
                continue;
            }
            
            int firstLen = runs[first].second - max(runs[first].first, l) + 1;
            int lastLen = min(runs[last].second, r) - runs[last].first + 1;
            
            int gain = 0;
            if (first + 1 == last) {
                gain = firstLen + lastLen;
            } else {
                int secondLen = runs[first + 1].second - runs[first + 1].first + 1;
                int prevLastLen = runs[last - 1].second - runs[last - 1].first + 1;
                gain = max({firstLen + secondLen, prevLastLen + lastLen, getMax(first + 1, last - 2)});
            }
            
            output.push_back(baseOnes + gain);
        }
        
        return output;
    }
};
