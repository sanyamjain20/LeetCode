class Solution {
public:
    long long lcm(long long a, long long b) { return a / gcd(a, b) * b; }

    long long f(long long x, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long ac = lcm(a, c);
        long long bc = lcm(b, c);
        long long abc = lcm(ab, c);

        return x / a + x / b + x / c - x / ab - x / ac - x / bc + x / abc;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long lo = min({a, b, c});
        long long hi = 2e9;

        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;

            if (f(mid, a, b, c) >= n)
                hi = mid;
            else
                lo = mid + 1;
        }

        return lo;
    }
};