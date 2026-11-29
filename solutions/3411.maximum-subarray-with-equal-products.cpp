class Solution {
    /** 3411. Maximum Subarray With Equal Products
     * https://leetcode.com/problems/maximum-subarray-with-equal-products/
     */
public:
    int maxLength(vector<int>& nums) {
        const int N = nums.size();
        int res = 2;
        for (int i = 0; i < N - 1; ++i) {
            int m = nums[i];
            int j = i + 1;
            for (; j < N; ++j) {
                if (1 == gcd(m, nums[j])) {
                    m = lcm(m, nums[j]);
                    continue;
                }
                if (j - i > res) res = j - i;
                break;
            }
            // cout << i << ',' << j << ':' << res << endl;
            if (N == j) {
                res = max(res, N - i);
                break;
            }
        }
        return res;
    }
};

class Solution {
public:
    int maxLength(vector<int>& nums) {
        const int N = nums.size();
        int res = 2;
        for (int l = 0; l < N - 1; ++l) {
            int prod = nums[l];
            int m = prod, d = prod;
            for (int r = l + 1; r < N; ++r) {
                prod *= nums[r];
                if (25200 < prod) break; // lcm(1,2,3,4,5,6,7,8,9,10) = 25200
                m = lcm(m, nums[r]);
                d = gcd(d, nums[r]);
                if (prod == m * d) res = max(res, r - l + 1);
                // cout << l << ',' << r << '@' << res << ':' << m << ' ' << d << endl;
            }
        }
        return res;
    }
};

class Solution {
    /** runtime error: signed integer overflow: 5 * 7621912650240000000 cannot be represented in type 'value_type' (aka 'long long') */
public:
    int maxLength(vector<int>& nums) {
        const int N = nums.size();
        // const vector<int> p10 = {1,1,1,0,1,0,1,0,0,0};
        vector<long long> products(N);
        products[0] = nums[0];
        for (int i = 1; i < N; ++i) products[i] = nums[i] * products[i - 1];
        // for (auto x: products) { cout << x << ','; } cout << endl;
        int res = 1;
        int j = 1;
        for (; j < N; ++j) {
            if (1 == gcd(products[j - 1], nums[j])) continue;
            if (j > res) res = j;
            break;
        }
        // cout << "0:" << res << endl;
        if (N == j) return N;
        else if (1 == res && 1 < gcd(products[j - 1], nums[j])) res = 2;
        for (int i = 1; i < N - 1; ++i) {
            for (j = i + 1; j < N; ++j) {
                const int n = products[j - 1] / products[i - 1];
                if (1 == gcd(n, nums[j])) continue;
                if (j - i > res) res = j - i;
                // cout << '(' << n << ',' << d << ')';
                break;
            }
            // cout << i << ':' << res << endl;
            if (N == j) {
                res = max(res, N - i);
                break;
            }
        }
        if (1 == res && (1 < gcd(products[j - 1], nums[j]))) res = 2;
        return res;
    }
};

// nums =n[1,2];
// nums = [4,6];
// nums = [2,2,8];
// nums = [1,3,9,5,9,5,1,5,7,5,5,8,6,3,7];
// nums = [1,2,8,3,5,5,9,3,5,6,7,5,5,6,6,7,7,3,5,1,2,2,1,7,6,8,3,4,7,3,1,5,5,4,4,6,8,8,7,6,3,8,7,3,6,10,8,7,4,8];