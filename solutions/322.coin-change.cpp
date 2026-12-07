class Solution {
    /** 322. Coin Change
     * https://leetcode.com/problems/coin-change/
     */
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1);
        for (int m = 1; m <= amount; ++m) {
            int cn = amount + 1;
            for (const int c: coins) {
                if (c > m) continue;
                if (-1 == dp[m - c]) continue;
                cn = min(cn, dp[m - c] + 1);
            }
            dp[m] = (cn > amount) ? -1 : cn;
        }
        return dp[amount];
    }
};

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;
        for (const int c: coins) {
            for (int m = c; m <= amount; ++m) {
                dp[m] = min(dp[m], dp[m - c] + 1);
            }
        }
        return (dp[amount] > amount) ? -1 : dp[amount];
    }
};

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        const int INF = amount + 1;
        vector<int> dp(amount + 1);
        for (int i = 1; i <= amount; ++i) {
            int best = INF;
            for (const int coin: coins) {
                if (0 <= i - coin) {
                    best = min(best, dp[i - coin] + 1);
                }
            }
            dp[i] = best;
        }
        return (dp[amount] > amount) ? -1 : dp[amount];
    }
};