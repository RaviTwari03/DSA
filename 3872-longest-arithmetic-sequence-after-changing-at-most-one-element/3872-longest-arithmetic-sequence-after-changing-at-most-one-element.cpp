class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<int> leftLen(n, 2), rightLen(n, 2);
        leftLen[0] = 1;
        for (int i = 2; i < n; ++i) {
            if (1LL * nums[i] - nums[i - 1] == 1LL * nums[i - 1] - nums[i - 2]) {
                leftLen[i] = leftLen[i - 1] + 1;
            }
        }

        rightLen[n - 1] = 1;
        for (int i = n - 3; i >= 0; --i) {
            if (1LL * nums[i + 1] - nums[i] == 1LL * nums[i + 2] - nums[i + 1]) {
                rightLen[i] = rightLen[i + 1] + 1;
            }
        }

        int ans = 2;
        for (int i = 0; i < n; ++i) {
            ans = max({ans, leftLen[i], rightLen[i]});
            if (i > 0) {
                ans = max(ans, leftLen[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, rightLen[i + 1] + 1);
            }
        }

        for (int i = 1; i < n - 1; ++i) {
            long long diff2 = 1LL * nums[i + 1] - nums[i - 1];
            if (diff2 % 2 != 0) continue;
            long long d = diff2 / 2;

            int leftPart = 1;
            if (i - 1 == 0 || (1LL * nums[i - 1] - nums[i - 2] == d)) {
                leftPart = leftLen[i - 1];
            }

            int rightPart = 1;
            if (i + 1 == n - 1 || (1LL * nums[i + 2] - nums[i + 1] == d)) {
                rightPart = rightLen[i + 1];
            }

            ans = max(ans, leftPart + 1 + rightPart);
        }

        return ans;
    }
};