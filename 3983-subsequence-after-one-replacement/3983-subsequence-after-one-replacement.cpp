class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());

        vector<int> pref(n, m);
        int p = 0;
        for (int i = 0; i < n; ++i) {
            while (p < m && t[p] != s[i]) {
                ++p;
            }
            if (p < m) {
                pref[i] = p;
                ++p;
            } else {
                break;
            }
        }

        if (pref[n - 1] < m) {
            return true;
        }
        if (n == 1) {
            return m >= 1;
        }

        vector<int> suff(n, -1);
        int q = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (q >= 0 && t[q] != s[i]) {
                --q;
            }
            if (q >= 0) {
                suff[i] = q;
                --q;
            } else {
                break;
            }
        }

        if (suff[1] > 0) {
            return true;
        }
        if (pref[n - 2] < m - 1) {
            return true;
        }

        for (int i = 1; i < n - 1; ++i) {
            int left = pref[i - 1];
            int right = suff[i + 1];
            if (left < m && right >= 0 && left + 1 < right) {
                return true;
            }
        }

        return false;
    }
};