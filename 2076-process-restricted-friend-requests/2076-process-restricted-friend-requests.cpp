class Solution {
public:
    int findSet(vector<int>& parent, int x) {
        if (parent[x] == x) return x;
        return parent[x] = findSet(parent, parent[x]);
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n);
        vector<vector<int>> comp(n);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
            comp[i].push_back(i);
        }

        vector<unordered_set<int>> forb(n);
        for (const auto& r : restrictions) {
            forb[r[0]].insert(r[1]);
            forb[r[1]].insert(r[0]);
        }

        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int pu = findSet(parent, req[0]);
            int pv = findSet(parent, req[1]);
            if (pu == pv) {
                ans.push_back(true);
                continue;
            }

            bool ok = true;
            for (int x : comp[pu]) {
                for (int y : comp[pv]) {
                    if (forb[x].count(y)) {
                        ok = false;
                        break;
                    }
                }
                if (!ok) break;
            }

            ans.push_back(ok);
            if (!ok) continue;

            if (comp[pu].size() < comp[pv].size()) {
                swap(pu, pv);
            }

            for (int x : comp[pu]) {
                for (int y : comp[pv]) {
                    forb[x].insert(y);
                    forb[y].insert(x);
                }
            }

            parent[pv] = pu;
            for (int y : comp[pv]) {
                comp[pu].push_back(y);
            }
            comp[pv].clear();
        }

        return ans;
    }
};

