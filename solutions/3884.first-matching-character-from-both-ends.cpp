class Solution {
    /** 3884. First Matching Character From Both Ends
     * https://leetcode.com/problems/first-matching-character-from-both-ends/
     */
public:
    int firstMatchingIndex(const string& s) {
        int l = 0, r = s.size() - 1;
        for (; l <= r; ++l, --r) {
            if (s[l] == s[r]) return l;
        }
        return -1;
    }
};