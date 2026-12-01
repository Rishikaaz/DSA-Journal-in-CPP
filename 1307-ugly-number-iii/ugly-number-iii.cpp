class Solution {
private:
    long long safeLcm(long long x, long long y, long long cap) {
        long long g = gcd(x, y);
        long long q = x / g;
        if (q > cap / y) return cap + 1;
        return q * y;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        const long long MAX_ANS = 2000000000LL;
        long long la = a, lb = b, lc = c;

        long long ab = safeLcm(la, lb, MAX_ANS);
        long long ac = safeLcm(la, lc, MAX_ANS);
        long long bc = safeLcm(lb, lc, MAX_ANS);
        long long abc = safeLcm(ab, lc, MAX_ANS);

        auto countUgly = [&](long long x) -> long long {
            return (x / la) + (x / lb) + (x / lc)
                 - (x / ab) - (x / ac) - (x / bc)
                 + (x / abc);
        };

        long long lo = 1, hi = MAX_ANS, ans = MAX_ANS;
        while (lo <= hi) {
            long long mid = lo + (hi - lo) / 2;
            if (countUgly(mid) >= n) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return static_cast<int>(ans);
    }
};