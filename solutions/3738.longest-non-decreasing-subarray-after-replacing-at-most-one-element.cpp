class Solution {
    /** 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element
     * https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/
     */
public:
    int longestSubarray(vector<int>& nums) {
        const int N = nums.size();
        int res = 1;
        vector<int> pref(N), suff(N);
        pref[0] = 1;
        for (int i = 1; i < N; ++i) {
            if (nums[i] >= nums[i - 1]) {
                pref[i] = pref[i - 1] + 1;
                if (pref[i] > res) res = pref[i];
            } else pref[i] = 1;
        }
        // for (auto x: pref) {cout << x << ',';} cout << endl;
        suff[N - 1] = 1;
        for (int i = N - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                suff[i] = suff[i + 1] + 1;
                if (suff[i] > res) res = suff[i];
            } else suff[i] = 1;
        }
        // for (auto x: suff) {cout << x << ',';} cout << endl;
        if (N > res) ++res;
        for (int i = 1; i < N - 1; ++i) {
            if (nums[i - 1] > nums[i + 1]) continue;
            res = max(res, pref[i - 1] + suff[i + 1] + 1);
            // cout << i << ':' << res << endl;
        }
        return res;
    }
};

class Solution {
public:
    int longestSubarray(const vector<int>& nums) {
        const int N = nums.size();
        if (N <= 2) return N;
        // int res = 1;
        // vector<int> pref(N), suff(N);
        // pref[0] = 1;
        // for (int i = 1; i < N; ++i) {
        //     if (nums[i] >= nums[i - 1]) {
        //         pref[i] = pref[i - 1] + 1;
        //         if (pref[i] > res) res = pref[i];
        //     } else pref[i] = 1;
        // }
        // for (auto x: pref) {cout << x << ',';} cout << endl;
        vector<int> suff(N);
        suff[N - 1] = 1;
        for (int i = N - 2; i >= 0; --i) {
            // if (nums[i] <= nums[i + 1]) {
            //     suff[i] = suff[i + 1] + 1;
            //     if (suff[i] > res) res = suff[i];
            // } else suff[i] = 1;
            suff[i] = (nums[i] <= nums[i + 1]) ? suff[i + 1] + 1 : 1;
        }
        // for (auto x: suff) {cout << x << ',';} cout << endl;
        // if (N > res) ++res;
        int res = min(N, suff[1] + 1);
        int pref = 1;
        for (int i = 1; i < N - 1; ++i) {
            // if (nums[i - 1] > nums[i + 1]) continue;
            // res = max(res, pref[i - 1] + suff[i + 1] + 1);
            // // cout << i << ':' << res << endl;
            if (nums[i - 1] <= nums[i + 1]) {
                res = max(res, pref + suff[i + 1] + 1);
            } else {
                res = max(res, max(pref, suff[i + 1]) + 1);
            }
            pref = (nums[i - 1] <= nums[i]) ? pref + 1 : 1;
            res = max(res, pref + 1);
        }
        return res;
    }
};

class Solution {
public:
    int longestSubarray(const vector<int>& nums) {
        const int N = nums.size();
        if (N <= 2) return N;
        int l = 1;
        while (l < N && nums[l - 1] <= nums[l]) ++l;
        int len_p = l;
        int res = min(N, len_p + 1);
        while (l < N) {
            int r = l + 1;
            while (r < N && nums[r - 1] <= nums[r]) ++r;
            int len = r - l;
            res = max(res, min(N, len + 1));
            // cout << format("{}: {}; {}: {}\n", l, len_p, r, len);
            if (1 == len_p || nums[l - 2] <= nums[l] ||
                1 == len || nums[l - 1] <= nums[l + 1]) {
                    res = max(res, len_p + len);
            }
            len_p = len;
            l = r;
        }
        return res;
    }
};

// [3,-4,-2]
// [5, 4, 1, 2, 3]