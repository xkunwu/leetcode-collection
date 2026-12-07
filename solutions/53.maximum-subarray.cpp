class Solution {
    /** 53. Maximum Subarray
     * https://leetcode.com/problems/maximum-subarray/
     */
public:
    int maxSubArray(const vector<int>& nums) {
        // const int N = nums.size();
        // vector<int> dp(N);
        // int res = dp[0] = nums[0];
        // for (int i = 1; i < N; ++i) {
        //     dp[i] = max(nums[i], nums[i] + dp[i - 1]);
        //     res = max(res, dp[i]);
        // }
        // // for (auto x: dp) {cout << x << ',';} cout << endl;
        int dp = nums.back();
        int res = dp;
        for (int i = nums.size() - 2; i >= 0; --i) {
            const int n = nums[i];
            dp = max(n, n + dp);
            if (dp > res) res = dp;
        }
        return res;
    }
};

class Solution {
public:
    int maxSubArray(const vector<int>& nums) {
        auto dnc = [&nums](this auto&& dnc, const int l, const int r) -> int {
            if (l == r) return nums[l];
            const int m = (l + r) / 2;
            int sum = dnc(l, m);
            sum = max(sum, dnc(m + 1, r));
            int ps = nums[m];
            int msum = ps;
            for (int i = m - 1; i >= l; --i) {
                ps += nums[i];
                if (ps > msum) msum = ps;
            }
            ps = msum;
            for (int i = m + 1; i <= r; ++i) {
                ps += nums[i];
                if (ps > msum) msum = ps;
            }
            // cout << format("{},{},{}: {}, {}\n", l, m, r, sum, msum);
            return (sum > msum) ? sum : msum;
        };
        return dnc(0, nums.size() - 1);
    }
};