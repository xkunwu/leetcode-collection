/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
    /** 108. Convert Sorted Array to Binary Search Tree
     * https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/
     */
public:
    TreeNode* sortedArrayToBST(const vector<int>& nums) {
        const int n = nums.size();
        struct Frame {
            int l, r;
            TreeNode** link;
        };
        // n <= 10^4 -> max stack depth is ceil(log2(10^4)) = 14
        array<Frame, 14> st;
        int top = 0;
        TreeNode* root = nullptr;
        st[top++] = {0, n - 1, &root};
        while (top > 0) {
            auto [l, r, link] = st[--top];
            const int m = l + (r - l) / 2;
            TreeNode* node = new TreeNode(nums[m]);
            *link = node;
            if (m + 1 <= r) {
                st[top++] = {m + 1, r, &node->right};
            }
            if (l <= m - 1) {
                st[top++] = {l, m - 1, &node->left};
            }
            // if (m + 1 < r) {
            //     st[top++] = {m + 1, r, &node->right};
            // } else if (m + 1 == r) node->right = new TreeNode(nums[r]);
            // if (m - 1 > l ) {
            //     st[top++] = {l, m - 1, &node->left};
            // } else if (m - 1 == l) node->left = new TreeNode(nums[l]);
        }
        return root;
    }
};

// class Solution {
// public:
//     TreeNode* sortedArrayToBST(const vector<int>& nums) {
//         const int n = nums.size();
//         TreeNode* nodes = new TreeNode[n];
//         int pos = 0;
//          vector<array<int, 3>> st;
//         st.reserve(32);
//         st.push_back({0, n - 1, pos});
//         while (!st.empty()) {
//             const auto [l, r, p] = st.back();
//             st.pop_back();
//             const int m = (l + r) / 2;
//             (nodes + p)->val = nums[m];
//             if (1 == r - m) {
//                 ++pos;
//                 (nodes + p)->right = nodes + pos;
//                 (nodes + pos)->val = nums[r];
//             } else if (1 < r - m) {
//                 st.push_back({m + 1, r, ++pos});
//                 (nodes + p)->right = nodes + pos;
//             }
//             if (1 == m - l) {
//                 ++pos;
//                 (nodes + p)->left = nodes + pos;
//                 (nodes + pos)->val = nums[l];
//             } else if (1 < m - l) {
//                 st.push_back({l, m - 1, ++pos});
//                 (nodes + p)->left = nodes + pos;
//             }
//         }
//         return nodes;
//     }
// };