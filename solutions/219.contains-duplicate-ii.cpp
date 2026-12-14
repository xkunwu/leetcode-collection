class Solution {
    /** 219. Contains Duplicate II
     * https://leetcode.com/problems/contains-duplicate-ii/
     */
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        if (0 == k) return false;
        const int n = nums.size();
        const int m = min(n, k);
        unordered_set<int> S;
        S.reserve(m);
        int r = 0;
        for (; r < m; ++r) {
            // const int nr = nums[r];
            // if (S.contains(nr)) return true;
            // S.insert(nr);
            if (!S.insert(nums[r]).second) return true;
        }
        // for (auto x: S) {cout << x << ',';} cout << endl;
        if (n == m) return false;
        for (; r < n; ++r) {
            // const int nr = nums[r];
            // if (S.contains(nr)) return true;
            // S.erase(nums[l++]);
            // S.insert(nr);
            if (!S.insert(nums[r]).second) return true;
            S.erase(nums[r - k]);
        }
        return false;
    }
};

class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        if (0 == k) return false;
        unordered_map<int, int> M;
        M.reserve(nums.size());
        for (int i = nums.size() - 1; i >= 0; --i) {
            if (auto [it, inserted] = M.try_emplace(nums[i], i); !inserted) {
                if (it->second - i <= k) return true;
                it->second = i;
            }
        }
        return false;
    }
};

// [1,2,1] 0