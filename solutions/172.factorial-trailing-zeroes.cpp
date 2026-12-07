class Solution {
    /** 172. Factorial Trailing Zeroes
     * https://leetcode.com/problems/factorial-trailing-zeroes/
     */
public:
    int trailingZeroes(int n) {
        int res = 0;
        // for (; 0 < n; n /= 5) res += n / 5;
        while (0 < n) {
            n /= 5;
            res += n;
        }
        return res;
    }
};

class Solution {
public:
    int trailingZeroes(int n) {
        return n / 5 + n / 25 + n / 125 + n / 625 + n / 3125;
    }
};