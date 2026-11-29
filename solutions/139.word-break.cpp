class Solution {
    /** 139. Word Break
     * https://leetcode.com/problems/word-break/
     */
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        const int N = s.size();
        string_view sv(s);
        vector<bool> dp(N + 1, false);
        dp[0] = true;
        for (int i = 1; i <= N; ++i) {
            // cout << i << ':';
            for (const string& word: wordDict) {
                const int len = word.size();
                if (len > i) continue;
                if (dp[i - len] && (word == sv.substr(i - len, len))) {
                    dp[i] = true;
                    // cout << word << endl;
                    break;
                }
            }
        }
        // for (auto x: dp) { cout << x << ','; } cout << endl;
        return dp[N];
    }
};

class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        const int N = s.size();
        string_view sv(s);
        vector<bool> dp(N + 1, false);
        dp[0] = true;
        for (int i = 0; i < N; ++i) {
            for (const string& word: wordDict) {
                const int len = word.size();
                if ((i + len) > N) continue;
                if (dp[i] && (word == sv.substr(i, len))) {
                    dp[i + len] = true;
                }
            }
        }
        return dp[N];
    }
};