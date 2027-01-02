class Solution {
    struct TrieNode {
        int next[26] = {};
        int index = -1;
        vector<int> palindromeSuffixes;
    };

    vector<TrieNode> trie;

    bool isPalindrome(const string& s, int left, int right) {
        while (left < right) {
            if (s[left++] != s[right--]) return false;
        }
        return true;
    }

    void insert(const string& word, int idx) {
        int node = 0;
        for (int i = (int)word.size() - 1; i >= 0; --i) {
            if (isPalindrome(word, 0, i)) {
                trie[node].palindromeSuffixes.push_back(idx);
            }
            int c = word[i] - 'a';
            if (!trie[node].next[c]) {
                trie[node].next[c] = trie.size();
                trie.emplace_back();
            }
            node = trie[node].next[c];
        }
        trie[node].index = idx;
        trie[node].palindromeSuffixes.push_back(idx);
    }

public:
    vector<vector<int>> palindromePairs(vector<string>& words) {
        trie.emplace_back();
        int n = words.size();
        for (int i = 0; i < n; ++i) {
            insert(words[i], i);
        }

        vector<vector<int>> ans;
        for (int i = 0; i < n; ++i) {
            int node = 0;
            const string& w = words[i];
            int len = w.size();
            bool matchedFull = true;

            for (int j = 0; j < len; ++j) {
                if (trie[node].index >= 0 && trie[node].index != i && isPalindrome(w, j, len - 1)) {
                    ans.push_back({i, trie[node].index});
                }
                int c = w[j] - 'a';
                if (!trie[node].next[c]) {
                    matchedFull = false;
                    break;
                }
                node = trie[node].next[c];
            }

            if (matchedFull) {
                for (int idx : trie[node].palindromeSuffixes) {
                    if (idx != i) {
                        ans.push_back({i, idx});
                    }
                }
            }
        }
        return ans;
    }
};
