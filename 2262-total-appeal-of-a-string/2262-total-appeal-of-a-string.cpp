class Solution {
public:
    long long appealSum(string s) {
        array<int, 26> lastPos;
        lastPos.fill(-1);

        long long cur = 0;
        long long total = 0;

        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            int c = s[i] - 'a';
            cur += i - lastPos[c];
            total += cur;
            lastPos[c] = i;
        }

        return total;
    }
};