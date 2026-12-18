class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> S(n + 1, 0), C(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            S[i + 1] = S[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        const long long INF = LLONG_MAX / 4;
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long cur = dp[j] + S[i] * (C[i] - C[j]) + 1LL * k * (C[n] - C[j]);
                if (cur < dp[i]) {
                    dp[i] = cur;
                }
            }
        }

        return dp[n];
    }
};