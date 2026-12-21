class Solution {
    /** 2104. Sum of Subarray Ranges
     * https://leetcode.com/problems/sum-of-subarray-ranges/
     */
public:
    long long subArrayRanges(vector<int>& nums) {
        long long res = 0;
        const int N = nums.size();
        for (int i = 0; i < N; ++i) {
            int maxi = nums[i];
            int mini = maxi;
            for (int j = i + 1; j < N; ++j) {
                maxi = max(maxi, nums[j]);
                mini = min(mini, nums[j]);
                res += maxi - mini;
            }
        }
        return res;
    }
};

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        long long res = 0;
        const int N = nums.size();
        int st[1001];
        st[0] = -1;
        int L = 0;
        for (int i = 0; i < N; ++i) {
            while (0 < L && nums[st[L]] < nums[i]) {
                const int m = st[L--];
                res += (long long) nums[m] * (m - st[L]) * (i - m);
            }
            st[++L] = i;
        }
        while (0 < L) {
            const int m = st[L--];
            res += (long long) nums[m] * (m - st[L]) * (N - m);
        }
        // L = 0;
        for (int i = 0; i < N; ++i) {
            while (0 < L && nums[st[L]] > nums[i]) {
                const int m = st[L--];
                res -= (long long) nums[m] * (m - st[L]) * (i - m);
            }
            st[++L] = i;
        }
        while (0 < L) {
            const int m = st[L--];
            res -= (long long) nums[m] * (m - st[L]) * (N - m);
        }
        return res;
    }
};

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        const int N = nums.size();
        int st[1001];
        st[0] = -1;
        auto subsum = [&](auto comp) {
            long long res = 0;
            int L = 0;
            for (int i = 0; i < N; ++i) {
                while (0 < L && comp(nums[st[L]], nums[i])) {
                    const int m = st[L--];
                    res += (long long) nums[m] * (m - st[L]) * (i - m);
                }
                st[++L] = i;
            }
            while (0 < L) {
                const int m = st[L--];
                res += (long long) nums[m] * (m - st[L]) * (N - m);
            }
            return res;
        };
        return subsum(less<>{}) - subsum(greater<>{});
    }
};