class Solution {
public:
    int minDeletion(string s, int k) {
        array<int, 26> freq{};
        for (char c : s) {
            ++freq[c - 'a'];
        }

        vector<int> counts;
        counts.reserve(26);
        for (int f : freq) {
            if (f > 0) {
                counts.push_back(f);
            }
        }

        int distinct = static_cast<int>(counts.size());
        if (distinct <= k) {
            return 0;
        }

        sort(counts.begin(), counts.end());

        int deletions = 0;
        int toRemove = distinct - k;
        for (int i = 0; i < toRemove; ++i) {
            deletions += counts[i];
        }

        return deletions;
    }
};