class Solution {
    /** 3983. Subsequence After One Replacement
     * https://leetcode.com/problems/subsequence-after-one-replacement/
     */
public:
    bool canMakeSubsequence(string s, string t) {
        const int m = s.size();
        const int n = t.size();
        if (n < m) return false;
        if (1 == m) return true;
        vector<int> pref(m, n);
        int i = 0;
        for (int j = 0; j < m && i < n; ++j) {
            while (i < n && s[j] != t[i]) ++i;
            if (i < n) pref[j] = i++;
        }
        // for (auto x: pref) {cout << x << ',';} cout << endl;
        if (n > pref[m - 1]) return true;
        vector<int> suff(m, -1);
        i = n - 1;
        for (int j = m - 1; j >= 0 && i >= 0; --j) {
            while (i >= 0 && s[j] != t[i]) --i;
            if (i >= 0) suff[j] = i--;
        }
        // for (auto x: suff) {cout << x << ',';} cout << endl;
        if (0 < suff[1]) return true;
        if (n - 1 > pref[m - 2]) return true;
        for (i = 1; i < m - 1; ++i) {
            if (1 < suff[i + 1] - pref[i - 1]) return true;
        }
        return false;
    }
};

class Solution {
public:
    bool canMakeSubsequence(const string& s, const string& t) {
        const int m = s.size();
        const int n = t.size();
        if (n < m) return false;
        if (1 == m) return true;
        int j0 = 0; // no modifications
        int j1 = 0; // modify once
        // for (const char c: t) {
        for (int i = 0; i < n && j1 < m; ++i) {
            const char c = t[i];
            j1 += (c == s[j1]);
            j1 = max(j1, j0 + 1);
            // if (m == j1) return true;
            j0 += (c == s[j0]);
        }
        // return false;
        return m == j1;
    }
};