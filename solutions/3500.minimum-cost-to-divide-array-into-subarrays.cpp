class Solution {
    /** 3500. Minimum Cost to Divide Array Into Subarrays
     * https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/
     */
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        const int N = nums.size();
        vector<long long> preN(N + 1);
        vector<long long> preC(N + 1);
        for (int i = 0; i < N; ++i) {
            preN[i + 1] = preN[i] + nums[i];
            preC[i + 1] = preC[i] + cost[i];
        }
        // for (auto x: preN) {cout << x << ',';} cout << endl;
        // for (auto x: preC) {cout << x << ',';} cout << endl;
        vector<long long> dp(N + 1);
        dp[N] = 0;
        for (int l = N - 1; l >= 0; --l) {
            long long best = LLONG_MAX;
            // cout << l << ':';
            for (int r = l + 1; r <= N; ++r) {
                const long long cur = preN[r] * (preC[r] - preC[l]) + dp[r];
                if (cur < best) best = cur;
                // cout << cur << ',';
            }
            dp[l] = best + 1LL * k * (preC[N] - preC[l]);
            // cout << 1LL * k * (preC[N] - preC[l]) << ';' << dp[l] << endl;
        }
        // for (auto x: dp) {cout << x << ',';} cout << endl;
        return dp[0];
    }
};

// nums = [3,1,4], cost = [4,6,6]
// 3 4 8   4 10 16
// (3+1*1) * 4 = 16
// (3+1+4+1*2)*(6+6) = 120

// (3+1+1*1) * (4+6) = 50
// (3+1+4+1*2)*6=60

// (3+1*1) * 4 = 16
// (3+1+1*2) * 6 = 36
// (3+1+4+1*3) * 6 = 66

// (3+1+4+1*1) * (4+6+6) = 144