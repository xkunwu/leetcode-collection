class Solution {
    /** 3934. Smallest Unique Subarray
     * https://leetcode.com/problems/smallest-unique-subarray/
     */
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        const int N = nums.size();
        const long long P = 31;
        const long long M = 1e9 + 9;
        auto unisub = [&](const int& len) -> bool {
            long long highest = 1;
            for (int i = 1; i < len; ++i) {
                highest = (highest * P) % M;
            }
            // cout << highest << ';';
            long long cur_hash = 0;
            for (int i = 0; i < len; ++i) {
                cur_hash = (cur_hash * P + nums[i]) % M;
            }
            // cout << cur_hash << ',';
            map<long long, int> frequencies;
            ++frequencies[cur_hash];
            for (int i = len; i < N; ++i) {
                const int remove = nums[i - len];
                const int income = nums[i];
                cur_hash = (cur_hash - (remove * highest) % M + M) % M;
                cur_hash = (cur_hash * P + income) % M;
                // cout << cur_hash << ',';
                ++frequencies[cur_hash];
            }
            for (const auto& [_, v]: frequencies) {
                if (1 == v) return true;
            }
            return false;
        };
        // for (int len = 1; len < N; ++len) {
        //     cout << len << ':';
        //     if (unisub(len)) return len;
        //     cout << endl;
        // }
        int l = 1, r = N - 1;
        int len = 0;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (unisub(mid)) {
                len = mid;
                r = mid - 1;
            } else l = mid + 1;
            // cout << mid << ":" << len << ';';
        }
        if (0 < len) return len;
        return N;
    }
};