class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v > 0) {
                ++diff[max(0, i - v)];
                --diff[min(n, i + v + 1)];
            }
        }
        ++diff[n];
        int isLit = 0, len = 0, ans = 0;
        for (int i = 0; i <= n; ++i) {
            isLit += diff[i];
            if (isLit > 0) {
                ans += (len + 2) / 3;
                len = 0;
            } else {
                ++len;
            }
        }
        return ans;
    }
};
