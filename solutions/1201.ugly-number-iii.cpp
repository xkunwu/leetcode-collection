class Solution {
    /** 1201. Ugly Number III
     * https://leetcode.com/problems/ugly-number-iii/
     */
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        const long long ab = lcm((long long) a, b);
        const long long bc = lcm((long long) b, c);
        const long long ca = lcm((long long) c, a);
        const long long abc = lcm(ab, c);
        // auto count = [](const int& s, const long long& e) {
        //     // long long n = 0;
        //     // for (long long i = s; i <= e; i += s) ++n;
        //     return e / s;
        // };
        auto count = [&](const long long& m) {
            const long long na = m / a, nb = m / b, nc = m / c;
            const long long nab = m / ab, nbc = m / bc, nca = m / ca;
            // cout << format("{},{},{},{},{},{}: {}\n", na, nb, nc, nab, nbc, nca, m);
            return na + nb + nc - nab - nbc - nca + m / abc;
        };
        long long r = abc;
        long long l = 1;
        const long long nabc = count(r);
        if (nabc == n) return r;
        // else if (nabc < n) { l = r + 1; r = a * b * c; }
        else if (nabc < n) { l = r + 1; r = 1000000000; }
        long long m;
        while (l <= r) {
            m = l + (r - l) / 2;
            // const long long na = count(a, m), nb = count(b, m), nc = count(c, m);
            // const long long nab = count(ab, m), nbc = count(bc, m), nca = count(ca, m);
            const long long cm = count(m);
            // cout << format(" {},{}: {}\n", l, r, cm);
            if (cm == n) break;
            else if (cm < n) l = m + 1;
            else r = m - 1;
        }
        for (;; --m) {
            if (0 == m % a || 0 == m % b || 0 == m % c) return m;
        }
    }
};

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        const long long ab = lcm((long long) a, b);
        const long long bc = lcm((long long) b, c);
        const long long ca = lcm((long long) c, a);
        const long long abc = lcm(ab, c);
        auto count = [&](const long long& m) {
            const long long na = m / a, nb = m / b, nc = m / c;
            const long long nab = m / ab, nbc = m / bc, nca = m / ca;
            return na + nb + nc - nab - nbc - nca + m / abc;
        };
        long long r = 2e9;
        long long l = 1;
        while (l < r) {
            long long m = l + (r - l) / 2;
            const long long cm = count(m);
            if (cm < n) l = m + 1;
            else r = m;
        }
        return l;
    }
};

// n = 1000000000; a = 2; b = 217983653; c = 336916467;
// n = 5; a = 2; b = 3; c = 3;
// n = 10000; a = 1; b = 2; c = 3;