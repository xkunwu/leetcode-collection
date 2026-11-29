class Solution {
    /** 22. Generate Parentheses
     * https://leetcode.com/problems/generate-parentheses/
     */
public:
    vector<string> generateParenthesis(int n) {
        int nob = 0, ncb = 0;
        vector<string> res;
        auto bt = [&](this auto&& bt, const string& cur) -> void {
            if (cur.size() == (n << 1)) {
                res.push_back(cur);
                return;
            }
            if (n > nob) {
                ++nob;
                bt(cur + '(');
                --nob;
            }
            if (ncb < nob) {
                ++ncb;
                bt(cur + ')');
                --ncb;
            }
        };
        bt("");
        return res;
    }
};

class Solution {
public:
    vector<string> generateParenthesis(int n) {
        int nob = 0, ncb = 0;
        vector<string> res;
        string cur(n << 1, ' ');
        auto bt = [&](this auto&& bt, const int& idx) -> void {
            if (idx == (n << 1)) {
                res.push_back(cur);
                return;
            }
            if (n > nob) {
                ++nob;
                cur[idx] = '(';
                bt(idx + 1);
                --nob;
            }
            if (ncb < nob) {
                ++ncb;
                cur[idx] = ')';
                bt(idx + 1);
                --ncb;
            }
        };
        bt(0);
        return res;
    }
};

class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> res;
        string cur(n << 1, ' ');
        auto bt = [&](this auto&& bt, const int& nob, const int& ncb) -> void {
            if (ncb == n) {
                res.push_back(cur);
                return;
            }
            if (n > nob) {
                cur[nob + ncb] = '(';
                bt(nob + 1, ncb);
            }
            if (ncb < nob) {
                cur[nob + ncb] = ')';
                bt(nob, ncb + 1);
            }
        };
        bt(0, 0);
        return res;
    }
};