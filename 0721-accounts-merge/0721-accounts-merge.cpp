class Solution {
    string find(unordered_map<string, string>& parent, const string& x) {
        if (parent[x] != x) {
            parent[x] = find(parent, parent[x]);
        }
        return parent[x];
    }

    void unite(unordered_map<string, string>& parent, const string& a, const string& b) {
        string ra = find(parent, a);
        string rb = find(parent, b);
        if (ra != rb) {
            parent[rb] = ra;
        }
    }

public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        unordered_map<string, string> parent;
        unordered_map<string, string> owner;

        for (const auto& acc : accounts) {
            const string& name = acc[0];
            for (size_t i = 1; i < acc.size(); ++i) {
                const string& email = acc[i];
                if (!parent.count(email)) {
                    parent[email] = email;
                }
                owner[email] = name;
                unite(parent, acc[1], email);
            }
        }

        unordered_map<string, vector<string>> groups;
        for (const auto& [email, _] : parent) {
            groups[find(parent, email)].push_back(email);
        }

        vector<vector<string>> result;
        result.reserve(groups.size());
        for (auto& [root, emails] : groups) {
            sort(emails.begin(), emails.end());
            vector<string> merged;
            merged.reserve(emails.size() + 1);
            merged.push_back(owner[root]);
            for (const string& e : emails) {
                merged.push_back(e);
            }
            result.push_back(move(merged));
        }

        return result;
    }
};