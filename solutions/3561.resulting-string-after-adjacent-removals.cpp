class Solution {
    /** 3561. Resulting String After Adjacent Removals
     * https://leetcode.com/problems/resulting-string-after-adjacent-removals/
     */
public:
    string resultingString(const string& s) {
        auto isConsecutive = [](const char a, const char b) {
            int diff = abs(a - b);
            return (1 == diff || 25 == diff);
        };
        string res;
        res.reserve(s.size());
        // for (auto& c: s) {
        for (const char c: s) {
            // if (!res.empty() && 12 == abs(13 - abs(c - res.back()))) res.pop_back();
            if (!res.empty() && isConsecutive(c, res.back())) res.pop_back();
            else res.push_back(c);
        }
        return res;
    }
};

class Solution {
public:
    string resultingString(string& s) {
        auto isConsecutive = [](const char a, const char b) {
            int diff = abs(a - b);
            return (1 == diff || 25 == diff);
        };
        int top = -1;
        for (const char c: s) {
            if (0 <= top && isConsecutive(c, s[top])) --top;
            else s[++top] = c;
        }
        s.resize(top + 1);
        return move(s);
    }
};