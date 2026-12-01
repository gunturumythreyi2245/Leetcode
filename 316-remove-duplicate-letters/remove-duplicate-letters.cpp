#include <string>
#include <vector>

class Solution {
public:
    std::string removeDuplicateLetters(std::string s) {
        std::vector<int> lastIndex(26, 0);
        for (int i = 0; i < s.length(); ++i) {
            lastIndex[s[i] - 'a'] = i;
        }
        
        std::vector<bool> seen(26, false);
        std::string result = "";
        
        for (int i = 0; i < s.length(); ++i) {
            int curr = s[i] - 'a';
            if (seen[curr]) continue;
            
            while (!result.empty() && result.back() > s[i] && i < lastIndex[result.back() - 'a']) {
                seen[result.back() - 'a'] = false;
                result.pop_back();
            }
            
            result.push_back(s[i]);
            seen[curr] = true;
        }
        
        return result;
    }
};