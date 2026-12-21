class Solution {
    int n1, n2;
    string s1, s2;
    unordered_set<long long> visited;

    long long encodeState(int i, int j, int diff) const {
        long long shifted = static_cast<long long>(diff + 1000);
        return (static_cast<long long>(i) << 24) |
               (static_cast<long long>(j) << 12) |
               shifted;
    }

    bool dfs(int i, int j, int diff) {
        if (i == n1 && j == n2) {
            return diff == 0;
        }

        long long key = encodeState(i, j, diff);
        if (visited.count(key)) {
            return false;
        }

        if (i < n1 && isdigit(static_cast<unsigned char>(s1[i]))) {
            int val = 0;
            for (int k = i; k < n1 && k < i + 3 && isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + val)) {
                    return true;
                }
            }
            visited.insert(key);
            return false;
        }

        if (j < n2 && isdigit(static_cast<unsigned char>(s2[j]))) {
            int val = 0;
            for (int k = j; k < n2 && k < j + 3 && isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - val)) {
                    return true;
                }
            }
            visited.insert(key);
            return false;
        }

        if (diff > 0) {
            if (j < n2 && dfs(i, j + 1, diff - 1)) {
                return true;
            }
        } else if (diff < 0) {
            if (i < n1 && dfs(i + 1, j, diff + 1)) {
                return true;
            }
        } else {
            if (i < n1 && j < n2 && s1[i] == s2[j] && dfs(i + 1, j + 1, 0)) {
                return true;
            }
        }

        visited.insert(key);
        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        this->s1 = move(s1);
        this->s2 = move(s2);
        n1 = static_cast<int>(this->s1.size());
        n2 = static_cast<int>(this->s2.size());
        visited.clear();
        return dfs(0, 0, 0);
    }
};