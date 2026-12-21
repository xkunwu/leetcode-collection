class Solution {
    /** 1992. Find All Groups of Farmland
     * https://leetcode.com/problems/find-all-groups-of-farmland/
     */
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        const int m = land.size();
        const int n = land[0].size();
        vector<vector<int>> res;
        for (int r = 0; r < m; ++r) {
            vector<int>& row = land[r];
            for (int c = 0; c < n; ++c) {
                if (1 == row[c]) {
                    int c1 = c + 1;
                    for (; c1 < n && row[c1]; ++c1);
                    int r1 = r + 1;
                    for (; r1 < m; ++r1) {
                        vector<int>& row1 = land[r1];
                        if (0 == row1[c1 - 1]) break;
                        ranges::fill(row1.begin() + c, row1.begin() + c1, -1);
                    }
                    // cout << r << ':'; for (auto x: row) {cout << x << ',';} cout << endl;
                    res.push_back({r, c, r1 - 1, c1 - 1});
                    c = c1;
                }
            }
        }
        return res;
    }
};

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        const int m = land.size();
        const int n = land[0].size();
        vector<vector<int>> res;
        for (int r = 0; r < m; ++r) {
            const vector<int>& row = land[r];
            const int* pre = (0 < r) ? land[r - 1].data() : nullptr;
            for (int c = 0; c < n; ++c) {
                if (0 == row[c]) continue;
                if (pre && 1 == pre[c]) continue;
                // if (0 < r && 1 == pre[c]) continue;
                // if (0 < c && 1 == row[c - 1]) continue;
                int c1 = c + 1;
                for (; c1 < n && row[c1]; ++c1);
                int r1 = r + 1;
                for (; r1 < m && land[r1][c]; ++r1);
                res.push_back({r, c, r1 - 1, c1 - 1});
                c = c1;
            }
        }
        return res;
    }
};