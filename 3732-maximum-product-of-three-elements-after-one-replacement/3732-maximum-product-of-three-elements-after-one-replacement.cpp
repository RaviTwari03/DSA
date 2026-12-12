class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long mx1 = 0, mx2 = 0;
        for (int x : nums) {
            long long v = llabs(static_cast<long long>(x));
            if (v > mx1) {
                mx2 = mx1;
                mx1 = v;
            } else if (v > mx2) {
                mx2 = v;
            }
        }
        return 100000LL * mx1 * mx2;
    }
};