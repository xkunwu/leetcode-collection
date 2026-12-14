class Solution {
    /** 2295. Replace Elements in an Array
     * https://leetcode.com/problems/replace-elements-in-an-array/
     */
public:
    vector<int> arrayChange(vector<int>& nums, const vector<vector<int>>& operations) {
        const int n = nums.size();
        unordered_map<int, int> M;
        // M.reserve(n + operations.size());
        M.reserve(n);
        for (int i = 0; i < n; ++i) {
            M[nums[i]] = i;
        }
        for (const auto& op: operations) {
            // const int i = M[op[0]];
            const int target = op[1];
            // nums[i] = t;
            // M[t] = i;
            auto node = M.extract(op[0]);
            nums[node.mapped()] = target;
            node.key() = target;
            M.insert(move(node));
        }
        return nums;
    }
};

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, const vector<vector<int>>& operations) {
        const int n = nums.size();
        static int M[1000001];
        for (int i = 0; i < n; ++i) {
            M[nums[i]] = i;
        }
        for (const auto& op: operations) {
            const int i = M[op[0]];
            const int target = op[1];
            nums[i] = target;
            M[target] = i;
        }
        return nums;
    }
};