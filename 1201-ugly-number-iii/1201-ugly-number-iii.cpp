class Solution {
    long long safeLcm(long long x, long long y) {
        long long g = std::gcd(x, y);
        if (x / g > LLONG_MAX / y) return LLONG_MAX;
        return (x / g) * y;
    }

    long long countUgly(long long x, long long a, long long b, long long c,
                        long long ab, long long bc, long long ac, long long abc) {
        return (x / a) + (x / b) + (x / c)
             - (x / ab) - (x / bc) - (x / ac)
             + (x / abc);
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = safeLcm(la, lb);
        long long bc = safeLcm(lb, lc);
        long long ac = safeLcm(la, lc);
        long long abc = safeLcm(ab, lc);

        long long lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (countUgly(mid, la, lb, lc, ab, bc, ac, abc) >= n) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return static_cast<int>(lo);
    }
};