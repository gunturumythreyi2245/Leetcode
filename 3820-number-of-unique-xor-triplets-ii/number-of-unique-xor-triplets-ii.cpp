class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        bitset<2048> pairs;
        int n = nums.size();
        for (int i = 0; i < n; ++i) {
            for (int j = i; j < n; ++j) {
                pairs.set(nums[i] ^ nums[j]);
            }
        }

        bitset<2048> triplets;
        for (int p = 0; p < 2048; ++p) {
            if (pairs.test(p)) {
                for (int x : nums) {
                    triplets.set(p ^ x);
                }
            }
        }

        return triplets.count();
    }
};
