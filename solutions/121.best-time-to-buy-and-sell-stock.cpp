class Solution {
    /** 121. Best Time to Buy and Sell Stock
     * https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
     */
public:
    int maxProfit(vector<int>& prices) {
        int hold = -prices[0], sell = 0;
        const int N = prices.size();
        for (int i = 1; i < N; ++i) {
            const int& price = prices[i];
            tie(hold, sell) = make_pair(
                max(hold, -price),
                max(hold + price, sell)
            );
        }
        return max(hold, sell);
    }
};

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int hold = -prices[0], sell = 0;
        const int N = prices.size();
        for (int i = 1; i < N; ++i) {
            const int& price = prices[i];
            sell = max(hold + price, sell);
            hold = max(hold, -price);
            // tie(hold, sell) = make_pair(
            //     max(hold, -price),
            //     max(hold + price, sell)
            // );
        }
        // return max(hold, sell);
        return sell;
    }
};

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int price = 10000;
        int profit = 0;
        for (const auto& p: prices) {
            if (p < price) price = p;
            else profit = max(profit, p - price);
        }
        return profit;
    }
};