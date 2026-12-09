class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());
        if (m > n) return false;

        bool canMap[128][128] = {};
        for (int c = 0; c < 128; ++c) {
            canMap[c][c] = true;
        }
        for (const auto& mp : mappings) {
            canMap[static_cast<unsigned char>(mp[0])][static_cast<unsigned char>(mp[1])] = true;
        }

        for (int i = 0; i <= n - m; ++i) {
            bool ok = true;
            for (int j = 0; j < m; ++j) {
                unsigned char sc = static_cast<unsigned char>(s[i + j]);
                unsigned char tc = static_cast<unsigned char>(sub[j]);
                if (!canMap[tc][sc]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return true;
        }

        return false;
    }
};