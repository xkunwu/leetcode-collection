class Solution {
	/** 1961. Check If String Is a Prefix of Array
	 * https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/
	 */
public:
    bool isPrefixString(string s, vector<string>& words) {
        string_view sv(s);
        const int n = s.length(), m = words.size();
        for (int pos = 0, j = 0; pos < n; ++j) {
            if (j == m) return false;
            const string& w = words[j];
            const int l = w.length();
            if (n < pos + l) return false;
            if (sv.substr(pos, l) != w) return false;
            pos += l;
        }
        return true;
    }
};

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string_view sv(s);
        int pos = 0;
        int n = s.length();
        for (const string& w: words) {
            const int l = w.length();
            n -= l;
            if (0 > n) return false;
            if (sv.substr(pos, l) != w) return false;
            if (0 == n) return true;
            pos += l;
        }
        return false;
    }
};

// "ccccccccc"
// ["c","cc"]