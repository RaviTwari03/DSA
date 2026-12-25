class Solution {
    bool matches(const string& word, const string& pattern) {
        if (word.size() != pattern.size()) return false;
        array<char, 26> p2w{};
        array<char, 26> w2p{};

        for (size_t i = 0; i < word.size(); ++i) {
            int p = pattern[i] - 'a';
            int w = word[i] - 'a';
            if (p2w[p] != 0 && p2w[p] != word[i]) return false;
            if (w2p[w] != 0 && w2p[w] != pattern[i]) return false;
            p2w[p] = word[i];
            w2p[w] = pattern[i];
        }
        return true;
    }

public:
    vector<string> findAndReplacePattern(vector<string>& words, string pattern) {
        vector<string> ans;
        for (const string& word : words) {
            if (matches(word, pattern)) {
                ans.push_back(word);
            }
        }
        return ans;
    }
};