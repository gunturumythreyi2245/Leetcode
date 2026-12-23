class Solution {
public:
    long long appealSum(string s) {
        long long ans = 0;
        long long curr = 0;
        vector<int> lastPos(26, -1);
        
        for (int i = 0; i < s.size(); ++i) {
            int c = s[i] - 'a';
            curr += i - lastPos[c];
            ans += curr;
            lastPos[c] = i;
        }
        
        return ans;
    }
};
