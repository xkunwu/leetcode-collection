class Solution {
    /** 2088. Count Fertile Pyramids in a Land
     * https://leetcode.com/problems/count-fertile-pyramids-in-a-land/
     */
public:
    int countPyramids(vector<vector<int>>& grid) {
        const int m = grid.size();
        const int n = grid[0].size();
        if (2 > m || 3 > n) return 0;
        vector<int> cur(grid.back());
        vector<int> nxt(n, 0);
        int res = 0;
        for (int r = m - 2; r >= 0; --r) {
            nxt[0] = grid[r][0];
            nxt[n - 1] = grid[r][n - 1];
            for (int c = n - 2; c >= 1; --c) {
                if (0 == grid[r][c] || 0 == cur[c] || 0 == cur[c - 1] || 0 == cur[c + 1]) {
                    nxt[c] = grid[r][c];
                } else {
                    nxt[c] = min(cur[c - 1], cur[c + 1]) + 1;
                    res += nxt[c] - 1;
                }
            }
            // for (auto x: nxt) {cout << x << ',';} cout << endl;
            swap(cur, nxt);
        }
        copy(grid[0].begin(), grid[0].end(), cur.begin());
        for (int r = 1; r < m; ++r) {
            nxt[0] = grid[r][0];
            nxt[n - 1] = grid[r][n - 1];
            for (int c = n - 2; c >= 1; --c) {
                if (0 == grid[r][c] || 0 == cur[c] || 0 == cur[c - 1] || 0 == cur[c + 1]) {
                    nxt[c] = grid[r][c];
                } else {
                    nxt[c] = min(cur[c - 1], cur[c + 1]) + 1;
                    res += nxt[c] - 1;
                }
            }
            // for (auto x: nxt) {cout << x << ',';} cout << endl;
            swap(cur, nxt);
        }
        return res;
    }
};

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        const int m = grid.size();
        const int n = grid[0].size();
        if (2 > m || 3 > n) return 0;
        int res = 0;
        for (int r = m - 2; r >= 0; --r) {
            int* __restrict__ cur = grid[r].data();
            const int* __restrict__ prev = grid[r + 1].data();
            for (int c = 1; c < n - 1; ++c) {
                if (cur[c] && prev[c] && prev[c - 1] && prev[c + 1]) {
                    cur[c] = min(prev[c - 1], prev[c + 1]) + 1;
                    res += cur[c] - 1;
                }
            }
        }
        int* __restrict__ row0 = grid[0].data();
        for (int c = 1; c < n - 1; ++c) row0[c] = (1 <= row0[c]);
        for (int r = 1; r < m; ++r) {
            int* __restrict__ cur = grid[r].data();
            const int* __restrict__ prev = grid[r - 1].data();
            for (int c = 1; c < n - 1; ++c) {
                if (0 == cur[c]) continue;
                if (prev[c] && prev[c - 1] && prev[c + 1]) {
                    cur[c] = min(prev[c - 1], prev[c + 1]) + 1;
                    res += cur[c] - 1;
                } else {
                    cur[c] = 1;
                }
            }
        }
        return res;
    }
};

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        const int m = grid.size();
        const int n = grid[0].size();
        if (2 > m || 3 > n) return 0;
        // vector<int> cur(n);
        // vector<int> nxt(n);
        // array<int, 1000> buf1, buf2;
        // int* cur = buf1.data();
        // int* nxt = buf2.data();
        int buf1[1000], buf2[1000];
        int* cur = buf1;
        int* nxt = buf2;
        auto count = [&](const int b, const int e, const int s) {
            // copy(grid[b].begin(), grid[b].end(), cur.begin());
            copy(grid[b].begin(), grid[b].end(), cur);
            int res = 0;
            for (int r = b + s; r != e; r += s) {
                const int* row = grid[r].data();
                nxt[0] = row[0];
                nxt[n - 1] = row[n - 1];
                for (int c = 1; c < n - 1; ++c) {
                    if (0 == row[c] || 0 == cur[c] || 0 == cur[c - 1] || 0 == cur[c + 1]) {
                        nxt[c] = row[c];
                    } else {
                        nxt[c] = min(cur[c - 1], cur[c + 1]) + 1;
                        res += nxt[c] - 1;
                    }
                }
                // for (auto x: nxt) {cout << x << ',';} cout << endl;
                swap(cur, nxt);
            }
            return res;
        };
        return count(m - 1, -1, -1) + count(0, m, 1);
    }
};