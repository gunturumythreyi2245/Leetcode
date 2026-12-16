class Solution:
    def maxActiveSectionsAfterTrade(self, s: str) -> int:
        n = len(s)
        ones = s.count('1')
        best_gain = 0
        prev_zeros = float('-inf')
        i = 0
        
        while i < n:
            start = i
            while i < n and s[i] == s[start]:
                i += 1
            
            if s[start] == '0':
                curr_zeros = i - start
                best_gain = max(best_gain, prev_zeros + curr_zeros)
                prev_zeros = curr_zeros
                
        return ones + best_gain
