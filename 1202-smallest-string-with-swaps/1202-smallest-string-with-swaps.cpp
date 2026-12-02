class Solution {
    int findSet(vector<int>& parent, int x) {
        if (parent[x] == x) return x;
        return parent[x] = findSet(parent, parent[x]);
    }

    void unite(vector<int>& parent, vector<int>& rank, int a, int b) {
        a = findSet(parent, a);
        b = findSet(parent, b);
        if (a == b) return;
        if (rank[a] < rank[b]) swap(a, b);
        parent[b] = a;
        if (rank[a] == rank[b]) rank[a]++;
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        vector<int> parent(n), rank(n, 0);
        iota(parent.begin(), parent.end(), 0);

        for (const auto& p : pairs) {
            unite(parent, rank, p[0], p[1]);
        }

        unordered_map<int, vector<int>> indicesByRoot;
        unordered_map<int, string> charsByRoot;
        indicesByRoot.reserve(n);
        charsByRoot.reserve(n);

        for (int i = 0; i < n; ++i) {
            int root = findSet(parent, i);
            indicesByRoot[root].push_back(i);
            charsByRoot[root].push_back(s[i]);
        }

        for (auto& [root, idxs] : indicesByRoot) {
            string& chars = charsByRoot[root];
            sort(chars.begin(), chars.end());
            for (size_t k = 0; k < idxs.size(); ++k) {
                s[idxs[k]] = chars[k];
            }
        }

        return s;
    }
};