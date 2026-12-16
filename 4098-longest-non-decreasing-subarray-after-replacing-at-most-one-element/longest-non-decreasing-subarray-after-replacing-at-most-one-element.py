from typing import List

class Solution:
    def longestSubarray(self, nums: List[int]) -> int:
        n = len(nums)
        ans = 1
        prev_len = 0
        l = 0
        
        while l < n:
            r = l
            while r + 1 < n and nums[r] <= nums[r + 1]:
                r += 1
            
            curr_len = r - l + 1
            ans = max(ans, min(n, curr_len + 1))
            
            if l > 0:
                if (prev_len == 1 or curr_len == 1 or 
                    nums[l - 2] <= nums[l] or nums[l - 1] <= nums[l + 1]):
                    ans = max(ans, prev_len + curr_len)
            
            prev_len = curr_len
            l = r + 1
            
        return ans
