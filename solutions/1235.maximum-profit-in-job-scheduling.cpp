class Solution {
    /** 1235. Maximum Profit in Job Scheduling
     * https://leetcode.com/problems/maximum-profit-in-job-scheduling/
     */
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        // ranges::sort(views::zip(endTime, startTime, profit));
        ranges::sort(views::zip(endTime, startTime, profit), {}, [](const auto& t) { return get<0>(t); });
        // for (auto x: startTime) {cout << x << ',';} cout << endl;
        // for (auto x: endTime) {cout << x << ',';} cout << endl;
        // for (auto x: profit) {cout << x << ',';} cout << endl;
        const int N = startTime.size();
        // vector<int> prev(N);
        // for (int i = 1; i < N; ++i) {
        //     const int s = startTime[i];
        //     // auto it = upper_bound(endTime.begin(), endTime.end(), s);
        //     auto it = upper_bound(endTime.begin(), endTime.begin() + i, s);
        //     prev[i] = it - endTime.begin();
        // }
        // for (auto x: prev) {cout << x << ',';} cout << endl;
        vector<int> dp(N + 1);
        // for (int i = 1; i <= N; ++i) {
        //     auto it = upper_bound(endTime.begin(), endTime.begin() + i - 1, startTime[i - 1]);
        //     const int prev = it - endTime.begin();
        //     dp[i] = max(dp[i - 1], profit[i - 1] + dp[prev]);
        // }
        for (int i = 0; i < N; ++i) {
            auto it = upper_bound(endTime.begin(), endTime.begin() + i, startTime[i]);
            const int prev = it - endTime.begin();
            dp[i + 1] = max(dp[i], profit[i] + dp[prev]);
        }
        return dp.back();
    }
};

class Solution {
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        const int N = startTime.size();
        vector<int> order(N);
        ranges::iota(order, 0);
        sort(order.begin(), order.end(), [&endTime](const int a, const int b) { return endTime[a] < endTime[b]; });
        // ranges::sort(views::zip(endTime, order));
        // vector<int> sortedEnd(N);
        // for (int i = 0; i < N; ++i) sortedEnd[i] = endTime[order[i]];
        vector<int> dp(N + 1);
        for (int i = 0; i < N; ++i) {
            const int cur = order[i];
            // const int prev = upper_bound(endTime.begin(), endTime.begin() + i, startTime[cur]) - endTime.begin();
            // const int prev = upper_bound(sortedEnd.begin(), sortedEnd.begin() + i, startTime[cur]) - sortedEnd.begin();
            const int prev = upper_bound(order.begin(), order.begin() + i, startTime[cur], [&endTime](int target, int idx) { return target < endTime[idx]; }) - order.begin();
            dp[i + 1] = max(dp[i], profit[cur] + dp[prev]);
        }
        return dp.back();
    }
};