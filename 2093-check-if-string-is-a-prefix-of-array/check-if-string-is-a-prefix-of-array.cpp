class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string prefix;
        for (const string& word : words) {
            prefix += word;
            if (prefix.size() > s.size()) {
                return false;
            }
            if (prefix.size() == s.size()) {
                return prefix == s;
            }
        }
        return false;
    }
};
