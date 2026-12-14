class Solution {
    /** 3732. Maximum Product of Three Elements After One Replacement
     * https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/
     */
public:
    long long maxProduct(vector<int>& nums) {
        vector<int> minmax = {100000, 100000, -100000, -100000,};
        int &min1 = minmax[0], &min2 = minmax[1];
        int &max1 = minmax[3], &max2 = minmax[2];
        for (const int n: nums) {
            if (n >= max1) {
                max2 = max1;
                max1 = n;
            } else if (n > max2) max2 = n;
            if (n <= min1) {
                min2 = min1;
                min1 = n;
            } else if (n < min2) min2 = n;
        }
        for (int& m: minmax) m = abs(m);
        nth_element(minmax.begin(), minmax.end() - 2, minmax.end());
        // for (int& m: minmax) {cout << m << ',';} cout << endl;
        return 100000LL * minmax[2] * minmax[3];
    }
};

class Solution {
public:
    long long maxProduct(const vector<int>& nums) {
        int max1 = abs(nums[0]);
        int max2 = 0;
        for (int i = nums.size() - 1; i > 0; --i) {
            const int n = abs(nums[i]);
            if (n > max1) {
                max2 = max1;
                max1 = n;
            } else if (n > max2) max2 = n;
        }
        return 100000LL * max1 * max2;
    }
};