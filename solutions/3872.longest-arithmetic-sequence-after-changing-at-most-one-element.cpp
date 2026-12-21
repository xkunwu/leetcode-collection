class Solution {
    /** 3872. Longest Arithmetic Sequence After Changing At Most One Element
     * https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/
     */
public:
    int longestArithmetic(vector<int>& nums) {
        const int N = nums.size();
        vector<int> pref(N), suff(N);
        pref[0] = 1; pref[1] = 2;
        for (int i = 2; i < N; ++i) {
            // int j = i - 1;
            // const int d = nums[j] - nums[i];
            // for (--j; 0 <= j && d == nums[j] - nums[j + 1]; --j);
            // pref[i] = i - j;
            pref[i] = (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) * (pref[i - 1] - 1) + 2;
        }
        // for (auto x: pref) {cout << x << ',';} cout << endl;
        suff[N - 1] = 1; suff[N - 2] = 2;
        for (int i = N - 3; i >= 0; --i) {
            // int j = i + 1;
            // const int d = nums[j] - nums[i];
            // for (++j; N > j && d == nums[j] - nums[j - 1]; ++j);
            // suff[i] = j - i;
            suff[i] = (nums[i] - nums[i + 1] == nums[i + 1] - nums[i + 2]) * (suff[i + 1] - 1) + 2;
        }
        // for (auto x: suff) {cout << x << ',';} cout << endl;
        int res = max(pref[N - 2], suff[1]) + 1;
        res = max(res, max(pref[N - 3], suff[2]) + 1);
        res = max(res, max(
            2 * (nums[2] - nums[0] == 2 * (nums[3] - nums[2])) + suff[2],
            2 * (nums[N - 1] - nums[N - 3] == 2 * (nums[N - 3] - nums[N - 4])) + pref[N - 3]
        ));
        for (int i = 2; i < N - 2; ++i) {
        // for (int i = 1; i < N - 1; ++i) {
            res = max(res, max(pref[i - 1], suff[i + 1]) + 1);
            const int df = nums[i + 1] - nums[i - 1];
            const int dl = nums[i - 1] - nums[i - 2];
            const int dr = nums[i + 2] - nums[i + 1];
            const int lenl = (df == 2 * dl) * (pref[i - 1] - 1) + 1;
            const int lenr = (df == 2 * dr) * (suff[i + 1] - 1) + 1;
            // if (1 & df) continue;
            // const int d = df / 2;
            // const int lenl = (2 <= i && d == nums[i - 1] - nums[i - 2]) * (pref[i - 1] - 1) + 1;
            // const int lenr = (N - 2 > i && d == nums[i + 2] - nums[i + 1]) * (suff[i + 1] - 1) + 1;
            res = max(res, lenl + 1 + lenr);
        }
        return res;
    }
};

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        const int N = nums.size();
        // auto search = [](const vector<int>& nums) {
        auto search = [N](auto it) {
            // const int N = nums.size();
            int res = 2;
            // int d = nums[1] - nums[0];
            int d = it[1] - it[0];
            int l = 0;
            for (int r = 2; r < N; ++r) {
                // int dn = nums[r] - nums[r - 1];
                int dn = it[r] - it[r - 1];
                if (dn == d) continue;
                int _r = r - 1, r_ = r + 1;
                // int b = nums[_r] + d;
                int b = it[_r] + d;
                // while (r_ < N && d == nums[r_] - b) b = nums[r_++];
                while (r_ < N && d == it[r_] - b) b = it[r_++];
                res = max(res, r_ - l);
                // cout << l << ',' << r << ':' << d << ',' << dn << ';' << r_ << '@' << res << endl;
                d = dn;
                l = _r;
            }
            return max(res, N - l);
        };
        // int res = search(nums);
        // reverse(nums.begin(), nums.end());
        // return max(res, search(nums));
        return max(search(nums.begin()), search(nums.rbegin()));
    }
};

// [5307,33937,67014,63692,53076,39756,62469,46931]
// [19334,19334,24488,58213,19334,19334,19334,19334,19334,19334]
// [95219,97921,12842,55588,98334]
// [1,2,3,4]