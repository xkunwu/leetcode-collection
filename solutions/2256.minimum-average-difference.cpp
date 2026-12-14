class Solution {
    /** 2256. Minimum Average Difference
     * https://leetcode.com/problems/minimum-average-difference/
     */
public:
    int minimumAverageDifference(vector<int>& nums) {
        const uint32_t n = nums.size();
        // vector<long long> presum(n + 1);
        // for (int i = 0; i < n; ++i) {
        //     presum[i + 1] = presum[i] + nums[i];
        // }
        // for (auto x: presum) {cout << x << ',';} cout << endl;
        // const long long maxsum = presum[n];
        uint64_t maxsum = accumulate(nums.begin(), nums.end(), 0ULL);
        if (0 == maxsum) return 0;
        int res = n - 1;
        // uint32_t minave = maxsum / n;
        uint32_t minave = ~0U;
        uint64_t lsum = 0;
        for (uint32_t i = 1; i < n; ++i) {
            lsum += nums[i - 1];
            uint64_t rsum = maxsum - lsum;
            const uint32_t ave_l = lsum / i;
            const uint32_t ave_r = rsum / (n - i);
            const uint32_t ave = (ave_l > ave_r) ? (ave_l - ave_r) : (ave_r - ave_l);
            if (ave >= minave) continue;
            minave = ave;
            res = i - 1;
            if (0 == minave) return res;
        }
        if (maxsum / n < minave) return n - 1;
        // for (int i = n - 1; i > 0; --i) {
        //     const int ave_l = presum[i] / i;
        //     const int ave_r = (maxsum - presum[i]) / (n - i);
        //     const int ave = abs(ave_l - ave_r);
        //     if (ave > minave) continue;
        //     minave = ave;
        //     res = i - 1;
        // }
        return res;
    }
};