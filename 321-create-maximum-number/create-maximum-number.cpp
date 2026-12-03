#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<int> maxNumber(vector<int>& nums1, vector<int>& nums2, int k) {
        int m = nums1.size();
        int n = nums2.size();
        vector<int> best(k, 0);

        int start = max(0, k - n);
        int end = min(k, m);

        for (int i = start; i <= end; i++) {
            vector<int> sub1 = maxSubsequence(nums1, i);
            vector<int> sub2 = maxSubsequence(nums2, k - i);
            vector<int> candidate = merge(sub1, sub2);
            if (greaterVec(candidate, 0, best, 0)) {
                best = candidate;
            }
        }

        return best;
    }

private:
    vector<int> maxSubsequence(vector<int>& nums, int k) {
        vector<int> stack;
        int drop = nums.size() - k;

        for (int num : nums) {
            while (!stack.empty() && drop > 0 && stack.back() < num) {
                stack.pop_back();
                drop--;
            }
            stack.push_back(num);
        }

        stack.resize(k);
        return stack;
    }

    vector<int> merge(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size();
        int n = nums2.size();
        vector<int> res(m + n);
        int i = 0, j = 0, r = 0;

        while (i < m || j < n) {
            if (greaterVec(nums1, i, nums2, j)) {
                res[r++] = nums1[i++];
            } else {
                res[r++] = nums2[j++];
            }
        }

        return res;
    }

    bool greaterVec(vector<int>& nums1, int i, vector<int>& nums2, int j) {
        while (i < nums1.size() && j < nums2.size() && nums1[i] == nums2[j]) {
            i++;
            j++;
        }
        return j == nums2.size() || (i < nums1.size() && nums1[i] > nums2[j]);
    }
};
