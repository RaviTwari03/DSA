class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> inDeg, outDeg;

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        int start = pairs[0][0];
        for (const auto& [u, out] : outDeg) {
            if (out - inDeg[u] == 1) {
                start = u;
                break;
            }
        }

        vector<int> path;
        path.reserve(pairs.size() + 1);
        vector<pair<int, int>> st;
        st.push_back({start, -1});

        while (!st.empty()) {
            int u = st.back().first;
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push_back({v, -1});
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};