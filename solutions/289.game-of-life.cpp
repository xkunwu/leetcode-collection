class Solution {
    /** 289. Game of Life
     * https://leetcode.com/problems/game-of-life/
     */
public:
    void gameOfLife(vector<vector<int>>& board) {
        const int m = board.size();
        const int n = board[0].size();
        auto countNeighbor = [&](const int& r, const int& c) {
            int res = -board[r][c];
            const int r0 = max(r - 1, 0), r1 = min(r + 1, m - 1);
            const int c0 = max(c - 1, 0), c1 = min(c + 1, n - 1);
            for (int ri = r0; ri <= r1; ++ri) {
                for (int ci = c0; ci <= c1; ++ci) {
                    res += board[ri][ci] & 1;
                }
            }
            return res;
        };
        for (int r = m - 1; r >= 0; --r) {
            for (int c = n - 1; c >= 0; --c) {
                const int nn = countNeighbor(r, c);
                // cout << nn << ' ';
                if (3 == nn) board[r][c] |= 2;
                else if (2 == nn && 1 == board[r][c]) board[r][c] |= 2;
            }
            // cout << endl;
        }
        for (int r = m - 1; r >= 0; --r) {
            for (int c = n - 1; c >= 0; --c) {
                board[r][c] >>= 1;
            }
        }
    }
};